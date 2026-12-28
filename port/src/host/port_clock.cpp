// the game's clock and the disc reads that depend on it, see include/game/port_clock.h
#include "game/port_clock.h"
#include "game/port_disc_direct.h"
#include "game/port_perf.h"
#include "game/port_runtime.h"

#include <aurora/time.hpp>
#include <dolphin/dvd.h>

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <memory>
#include <mutex>

// aurora keeps its clock hook out of the public headers. OSGetTime and OSGetTick read game_clock, which is the native
// clock scaled, so replacing the native source before OSInit makes both count ticks
namespace aurora::time::internal {
using NowFunction = native_clock::time_point (*)() noexcept;
void set_now_function(NowFunction FUNCTION) noexcept;
} // namespace aurora::time::internal

namespace {

// FEPOR_SPEED was set: the clock counts retraces from the start and stays that way. nothing writes it after fepor_clock_init
bool TICKED;
bool MAX_SPEED;
double FACTOR = 1.0;

std::atomic<uint64_t> TICKS{0};
std::atomic<uint64_t> TICK_NS{0};

// the clock the game sees is either the real clock or the tick clock. CLOCK_MUTEX guards everything below up to STATS, a read of
// OSGetTime from any thread takes it
std::mutex CLOCK_MUTEX;
// the time the SDK sees while ticked: the tick time plus one microsecond for every read, so a loop that waits on OSGetTime
// inside one tick still ends. while not ticked the SDK sees steady_clock plus REAL_OFFSET, which takes out the time a pause froze
int64_t TIME_NS;
int64_t REAL_OFFSET;
int64_t LAST_NS;
// the same offset for fepor_game_ns, which counts in steady_clock from the start of the run while not ticked
int64_t GAME_DELTA_REAL;
FeporClockStats STATS;
constexpr int64_t READ_STEP_NS = 1000;

std::atomic<bool> HELD{false};

std::mutex TICK_MUTEX;
std::condition_variable TICK_CHANGED;

int64_t steady_ns() {
  return std::chrono::duration_cast<aurora::time::native_clock::duration>(
             std::chrono::steady_clock::now().time_since_epoch())
      .count();
}

// where the real clock stood when a pause froze it, 0 while it runs. under CLOCK_MUTEX like the offsets
int64_t FROZEN_NS;
int64_t real_ns() {
  return FROZEN_NS ? FROZEN_NS : steady_ns();
}

// the real clock fepor_game_ns reads while the game clock is not ticked: steady_clock from the start of the run
const int64_t RUN_START_NS = steady_ns();
int64_t run_ns() {
  return real_ns() - RUN_START_NS;
}

aurora::time::native_clock::time_point tick_native_now() noexcept {
  int64_t NS;
  {
    std::lock_guard<std::mutex> LOCK(CLOCK_MUTEX);
    if (TICKED) {
      TIME_NS += READ_STEP_NS;
      NS = TIME_NS;
    } else {
      NS = real_ns() + REAL_OFFSET;
    }
    if (NS < LAST_NS) {
      STATS.BACKWARDS++;
    } else {
      LAST_NS = NS;
    }
  }
  return aurora::time::native_clock::time_point{aurora::time::native_clock::duration{NS}};
}

struct Pending {
  DVDFileInfo *INFO;
  DVDCallback FINISHED;
  bool DONE = false;
  s32 RESULT = 0;
};

std::mutex DISC_MUTEX;
std::condition_variable DISC_DONE;
std::deque<std::shared_ptr<Pending>> PENDING;
std::atomic<int> PENDING_COUNT{0};

// runs on aurora's disc thread, or on the caller when that thread is down. it only records the result
void disc_finished(s32 RESULT, DVDFileInfo *INFO) {
  fepor_perf_disc_end(INFO);
  {
    std::lock_guard<std::mutex> LOCK(DISC_MUTEX);
    for (const auto &REQUEST : PENDING) {
      if (REQUEST->INFO == INFO && !REQUEST->DONE) {
        REQUEST->RESULT = RESULT;
        REQUEST->DONE = true;
        break;
      }
    }
  }
  DISC_DONE.notify_all();
}

} // namespace

extern "C" {

int fepor_clock_init(void) {
  // the hook goes in whatever FEPOR_SPEED says: aurora anchors its game clock to it at this call, so it cannot be put in
  // later. while the clock is not ticked it returns steady_clock, which is what aurora's own source returns. with FEPOR_SPEED
  // set the mode is ticked before the hook goes in, so its first read is already tick time
  const char *VALUE = std::getenv("FEPOR_SPEED");
  if (!VALUE || !*VALUE) {
    aurora::time::internal::set_now_function(tick_native_now);
    return 1;
  }
  if (std::strcmp(VALUE, "max") == 0) {
    MAX_SPEED = true;
  } else {
    char *END;
    const double NUMBER = std::strtod(VALUE, &END);
    if (END == VALUE || *END || !std::isfinite(NUMBER) || NUMBER <= 0 || NUMBER > 1.0e6) {
      std::fprintf(stderr, "fepor: FEPOR_SPEED must be 1, a positive number or max, not %s\n", VALUE);
      return 0;
    }
    FACTOR = NUMBER;
  }
  TICKED = true;
  aurora::time::internal::set_now_function(tick_native_now);
  std::printf("fepor: speed %s, game time counts retraces\n", VALUE);
  return 1;
}

int fepor_speed_enabled(void) {
  return TICKED;
}

int fepor_speed_fast(void) {
  return TICKED && (MAX_SPEED || FACTOR != 1.0);
}

int fepor_speed_is_max(void) {
  return MAX_SPEED;
}

double fepor_speed_factor(void) {
  return FACTOR;
}

unsigned long long fepor_game_ns(void) {
  std::lock_guard<std::mutex> LOCK(CLOCK_MUTEX);
  if (TICKED) {
    return TICK_NS.load(std::memory_order_acquire);
  }
  return static_cast<unsigned long long>(run_ns() + GAME_DELTA_REAL);
}

void fepor_clock_stats(FeporClockStats *OUT) {
  std::lock_guard<std::mutex> LOCK(CLOCK_MUTEX);
  *OUT = STATS;
}

unsigned long long fepor_tick_count(void) {
  return TICKS.load(std::memory_order_acquire);
}

unsigned long long fepor_tick_ns(void) {
  return TICK_NS.load(std::memory_order_acquire);
}

void fepor_clock_tick(unsigned long long PERIOD_NS) {
  {
    std::lock_guard<std::mutex> LOCK(CLOCK_MUTEX);
    TICK_NS.fetch_add(PERIOD_NS, std::memory_order_acq_rel);
    if (TICKED) {
      TIME_NS += static_cast<int64_t>(PERIOD_NS);
    }
  }
  {
    std::lock_guard<std::mutex> LOCK(TICK_MUTEX);
    TICKS.fetch_add(1, std::memory_order_acq_rel);
  }
  TICK_CHANGED.notify_all();
}

void fepor_clock_hold(int ON) {
  HELD.store(ON != 0, std::memory_order_release);
  if (!ON) {
    TICK_CHANGED.notify_all();
  }
}

void fepor_clock_freeze(int ON) {
  std::lock_guard<std::mutex> LOCK(CLOCK_MUTEX);
  if (ON) {
    if (!FROZEN_NS) FROZEN_NS = steady_ns();
  } else if (FROZEN_NS) {
    const int64_t PASSED = steady_ns() - FROZEN_NS;
    REAL_OFFSET -= PASSED;
    GAME_DELTA_REAL -= PASSED;
    FROZEN_NS = 0;
  }
}

int fepor_clock_held(void) {
  return HELD.load(std::memory_order_acquire);
}

void fepor_clock_wait_tick(void) {
  fepor_blocking_begin();
  {
    std::unique_lock<std::mutex> LOCK(TICK_MUTEX);
    const uint64_t START = TICKS.load(std::memory_order_acquire);
    // the bound keeps a thread from outliving a window that closed. a held clock waits past it
    do {
      TICK_CHANGED.wait_for(LOCK, std::chrono::seconds(2), [START] { return TICKS.load() != START; });
    } while (HELD.load(std::memory_order_acquire) && TICKS.load() == START);
  }
  fepor_blocking_end();
}

BOOL fepor_disc_read_async(DVDFileInfo *INFO, void *ADDR, s32 LENGTH, s32 OFFSET, DVDCallback FINISHED, s32 PRIO) {
  auto REQUEST = std::make_shared<Pending>();
  REQUEST->INFO = INFO;
  REQUEST->FINISHED = FINISHED;
  {
    std::lock_guard<std::mutex> LOCK(DISC_MUTEX);
    PENDING.push_back(REQUEST);
    PENDING_COUNT++;
  }
  fepor_perf_disc_start(INFO, LENGTH);
  const BOOL RESULT = DVDReadAsyncPrio(INFO, ADDR, LENGTH, OFFSET, disc_finished, PRIO);
  if (!RESULT) {
    std::lock_guard<std::mutex> LOCK(DISC_MUTEX);
    for (auto IT = PENDING.begin(); IT != PENDING.end(); ++IT) {
      if (*IT == REQUEST) {
        PENDING.erase(IT);
        PENDING_COUNT--;
        break;
      }
    }
  }
  return RESULT;
}

int fepor_disc_pending(void) {
  return PENDING_COUNT.load(std::memory_order_acquire);
}

// delivers what was pending when it started. each request waits for aurora's thread to finish the read, which takes
// real time but no game time, then its callback runs on this thread, which holds the baton. the other threads get a
// turn after every callback
int fepor_disc_settle(void) {
  if (PENDING_COUNT.load(std::memory_order_acquire) == 0) return 0;
  size_t COUNT;
  {
    std::lock_guard<std::mutex> LOCK(DISC_MUTEX);
    COUNT = PENDING.size();
  }
  static const bool LOG = std::getenv("FEPOR_SPEED_LOG") != nullptr;
  int DELIVERED = 0;
  if (LOG && COUNT) {
    std::printf("fepor: disc settle tick %llu pending %zu\n", fepor_tick_count(), COUNT);
  }
  while (COUNT-- > 0) {
    std::shared_ptr<Pending> REQUEST;
    {
      std::unique_lock<std::mutex> LOCK(DISC_MUTEX);
      if (PENDING.empty()) {
        break;
      }
      REQUEST = PENDING.front();
      DISC_DONE.wait(LOCK, [&REQUEST] { return REQUEST->DONE; });
      PENDING.pop_front();
      PENDING_COUNT--;
    }
    DELIVERED++;
    if (LOG || REQUEST->RESULT < 0) {
      std::printf("fepor: disc read result %d at tick %llu\n", static_cast<int>(REQUEST->RESULT), fepor_tick_count());
    }
    fepor_disc_read_result(REQUEST->INFO, REQUEST->RESULT);
    REQUEST->INFO->callback = REQUEST->FINISHED;
    if (REQUEST->FINISHED) {
      REQUEST->FINISHED(REQUEST->RESULT, REQUEST->INFO);
    }
    // a disc finishes one read at a time with the game's threads running between them. the decode job ring of
    // DecodeRequest holds 32 jobs and wraps to empty when a burst of completions queues that many
    if (COUNT > 0) {
      fepor_blocking_begin();
      fepor_blocking_end();
    }
  }
  return DELIVERED;
}

}
