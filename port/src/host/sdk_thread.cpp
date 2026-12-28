#include <dolphin/dolphin.h>
#include "game/port_clock.h"
#include "game/port_runtime.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#include <intrin.h>
#endif

// adapted from dusklight src/dusk/osthread.cpp
//
// the default keeps the GameCube's thread model (FEPOR_SCHED=baton or unset). there a thread keeps the processor until
// it blocks, yields or sleeps, and a woken thread of higher priority takes over at once. with the baton only the thread
// named RUNNER runs game code, and the baton moves at the same points the native scheduler switches. code that runs at
// interrupt level on the GameCube (DVD callbacks, ARAM and card completions) runs on Aurora's own threads and still
// excludes the game threads through OSDisableInterrupts. FEPOR_SCHED=parallel runs the game threads in parallel on
// the host instead
namespace {
struct ThreadData {
  void *(*ENTRY)(void *);
  void *ARG;
  bool STARTED = false;
  bool CANCELLED = false;
  // suspended or woken while suspended, makeReady runs once the suspend count is zero again
  bool PARKED = false;
};

struct ThreadState {
  std::mutex MUTEX;
  // where each thread waits for its turn, made at its first wait and kept. only wake() signals one
  std::unordered_map<OSThread *, std::condition_variable> TURNS;
  // yielding threads that wait for a change, and threads that wait for another one to end
  std::condition_variable POLL;
  std::condition_variable ENDED;
  std::unordered_map<OSThread *, std::shared_ptr<ThreadData>> THREADS;
  s32 SCHEDULER_DEPTH = 0;
  std::atomic<u64> EVENTS{0};
  std::atomic<s32> POLLERS{0};
  // waits of a yielding thread, those that lasted until the window thread was back and those that ran out, for the dump
  u64 POLL_WAITS = 0;
  u64 TICK_WAITS = 0;
  u64 TICK_TIMEOUTS = 0;
  // FEPOR_TEST_SCHED_WAKE_ALL=1: every signal wakes every thread and a poll waits a millisecond, as before pf3
  bool WAKE_ALL = false;
  // the window thread is in its frame wait, the only time the game has nothing to do
  std::atomic<bool> WINDOW_SLEEPING{false};
  // who holds MUTEX and from where, for the stall dump
  std::atomic<unsigned long> OWNER_TID{0};
  std::atomic<void *> OWNER_PC{nullptr};
  // set once from FEPOR_SCHED (unset means the baton), scheduling starts when the first game thread is created
  bool BATON = false;
  bool SCHEDULING = false;
  bool ANNOUNCED = false;
  OSThread *RUNNER = nullptr;
  OSThread *MAIN = nullptr;
  // threads waiting for the baton, in arrival order
  std::vector<OSThread *> READY;
  // the window thread and the game threads, foreign threads never take part
  std::unordered_set<OSThread *> SCHEDULED;
  u64 YIELD_EVENTS = 0;
  size_t YIELD_STREAK = 0;
  // FEPOR_SCHED_TRACE: what moved the baton in this tick, threads by order of creation (the window thread is 0)
  bool TRACE = false;
  u64 TRACE_TICK = 0;
  u64 TRACE_SAME = 0;
  std::string TRACE_NOW;
  std::string TRACE_LAST;
  std::unordered_map<OSThread *, int> ORDINALS;
  std::unordered_set<OSThread *> YIELDED;
};

#ifdef _WIN32
#define NOTE_OWNER(PC) (state().OWNER_TID = GetCurrentThreadId(), state().OWNER_PC = (PC))
#define CLEAR_OWNER() (state().OWNER_TID = 0)
#else
#define NOTE_OWNER(PC) ((void)(PC))
#define CLEAR_OWNER() ((void)0)
#endif

ThreadState &state() {
  // detached workers can still be running during process teardown
  static auto *STATE = [] {
    auto *CREATED = new ThreadState;
    const char *MODE = std::getenv("FEPOR_SCHED");
    CREATED->BATON = !MODE || std::strcmp(MODE, "parallel") != 0;
    const char *WAKE = std::getenv("FEPOR_TEST_SCHED_WAKE_ALL");
    CREATED->WAKE_ALL = WAKE && WAKE[0] == '1';
    CREATED->TRACE = std::getenv("FEPOR_SCHED_TRACE") != nullptr;
    return CREATED;
  }();
  return *STATE;
}

// a thread that yields in a loop to poll gets this many plain yields before it starts to sleep between them,
// and only while the window thread waits for the next frame
constexpr u32 POLL_SPINS = 8;
constexpr auto POLL_SLEEP = std::chrono::milliseconds(1);
// under the baton only the window thread or a disc callback can change what an idle poll loop looks at while the window
// thread sleeps, and both signal. the bound is one PAL frame in case something else does
constexpr auto POLL_TICK = std::chrono::milliseconds(20);
// a gap this long between two yields means the thread did real work, so its polling starts over
constexpr auto POLL_GAP = std::chrono::milliseconds(2);

thread_local bool INTERRUPTS_ENABLED = true;
thread_local bool SCHEDULED_THREAD = false;
thread_local u32 BLOCKING = 0;
thread_local u32 POLLS = 0;
thread_local u64 LAST_EVENTS = 0;
thread_local std::chrono::steady_clock::time_point LAST_YIELD;
thread_local OSThread *CURRENT = nullptr;
thread_local OSThread DEFAULT_THREAD{};

class ThreadLock {
public:
  ThreadLock() : LOCK(state().MUTEX, std::defer_lock) {
    if (INTERRUPTS_ENABLED) {
      LOCK.lock();
#ifdef _WIN32
      NOTE_OWNER(_ReturnAddress());
#endif
    } else {
      LOCK = std::unique_lock<std::mutex>(state().MUTEX, std::adopt_lock);
    }
  }

  ~ThreadLock() {
    if (!INTERRUPTS_ENABLED) {
      LOCK.release();
    } else {
      CLEAR_OWNER();
    }
  }

  std::unique_lock<std::mutex> LOCK;
};

std::condition_variable &turnOf(OSThread *THREAD) {
  return state().TURNS[state().WAKE_ALL ? nullptr : THREAD];
}

void wakeAll() {
  state().TURNS[nullptr].notify_all();
  state().POLL.notify_all();
  state().ENDED.notify_all();
}

// lets one thread look again at what it waits for, the caller holds the lock
void wake(OSThread *THREAD) {
  if (state().WAKE_ALL) {
    wakeAll();
  } else {
    turnOf(THREAD).notify_one();
  }
}

// the caller holds the lock. a sleeping poller wakes on any change a thread makes
void signalChange() {
  state().EVENTS++;
  if (state().WAKE_ALL) {
    wakeAll();
  } else if (state().POLLERS > 0) {
    state().POLL.notify_all();
  }
}

ThreadData *dataOf(OSThread *THREAD) {
  auto IT = state().THREADS.find(THREAD);
  return IT == state().THREADS.end() ? nullptr : IT->second.get();
}

bool scheduled(OSThread *THREAD) {
  return state().SCHEDULING && state().SCHEDULED.count(THREAD) != 0;
}

// writes the switches of a tick to stdout once the next tick has one, a tick like the last one only counts. turns of the retrace
// wait that nothing else ran in are folded. the caller holds the lock
void traceFlush() {
  ThreadState &S = state();
  static const std::string TURN = "b0 r0 >0 ";
  std::string LINE;
  for (size_t AT = 0; AT < S.TRACE_NOW.size();) {
    size_t TURNS = 0;
    while (S.TRACE_NOW.compare(AT, TURN.size(), TURN) == 0) {
      TURNS++;
      AT += TURN.size();
    }
    if (TURNS) {
      LINE += "t" + std::to_string(TURNS) + " ";
      continue;
    }
    const size_t END = S.TRACE_NOW.find(' ', AT) + 1;
    LINE.append(S.TRACE_NOW, AT, END - AT);
    AT = END;
  }
  S.TRACE_NOW.clear();
  if (LINE == S.TRACE_LAST) {
    S.TRACE_SAME++;
    return;
  }
  std::printf("fepor: switches +%llu\nfepor: switches %llu %s\n", static_cast<unsigned long long>(S.TRACE_SAME),
              static_cast<unsigned long long>(S.TRACE_TICK), LINE.c_str());
  S.TRACE_SAME = 0;
  S.TRACE_LAST = LINE;
}

// b gives the baton up for a host wait, s sleeps, p is suspended, x ends, r is put in line, > gets the baton. a thread that only
// yielded and gets its turn again is left out, how often a poll loop runs depends on real time
void trace(char WHAT, OSThread *THREAD) {
  ThreadState &S = state();
  if (!S.TRACE || !S.SCHEDULING) {
    return;
  }
  if (WHAT == '>' && S.YIELDED.erase(THREAD) != 0) {
    return;
  }
  const u64 TICK = fepor_tick_count();
  if (TICK != S.TRACE_TICK) {
    traceFlush();
    S.TRACE_TICK = TICK;
  }
  S.TRACE_NOW += WHAT;
  S.TRACE_NOW += std::to_string(S.ORDINALS[THREAD]);
  S.TRACE_NOW += ' ';
}

// hands the baton to the ready thread of the highest priority, the oldest of those
void dispatch() {
  ThreadState &S = state();
  if (S.RUNNER) {
    return;
  }
  auto BEST = S.READY.end();
  for (auto IT = S.READY.begin(); IT != S.READY.end(); ++IT) {
    if (BEST == S.READY.end() || (*IT)->priority < (*BEST)->priority) {
      BEST = IT;
    }
  }
  if (BEST == S.READY.end()) {
    return;
  }
  S.RUNNER = *BEST;
  S.READY.erase(BEST);
  trace('>', S.RUNNER);
  S.RUNNER->state = OS_THREAD_STATE_RUNNING;
  wake(S.RUNNER);
}

// puts a thread in line for the baton unless it is suspended
void makeReady(OSThread *THREAD, bool FORCE = false) {
  ThreadState &S = state();
  if (!S.SCHEDULED.count(THREAD)) {
    return;
  }
  ThreadData *DATA = dataOf(THREAD);
  if (THREAD->suspend > 0 && !FORCE) {
    if (DATA) {
      DATA->PARKED = true;
    }
    return;
  }
  if (DATA) {
    DATA->PARKED = false;
  }
  if (THREAD == S.RUNNER) {
    return;
  }
  if (std::find(S.READY.begin(), S.READY.end(), THREAD) == S.READY.end()) {
    S.READY.push_back(THREAD);
    trace('r', THREAD);
  }
  if (THREAD->state != OS_THREAD_STATE_MORIBUND) {
    THREAD->state = OS_THREAD_STATE_READY;
  }
  signalChange();
  dispatch();
}

void giveUp(OSThread *SELF, char WHY) {
  ThreadState &S = state();
  if (S.RUNNER == SELF) {
    trace(WHY, SELF);
    S.RUNNER = nullptr;
    dispatch();
  }
}

void takeBaton(OSThread *SELF, std::unique_lock<std::mutex> &LOCK) {
  ThreadState &S = state();
  turnOf(SELF).wait(LOCK, [&] { return S.RUNNER == SELF; });
  if (SELF->state != OS_THREAD_STATE_MORIBUND) {
    SELF->state = OS_THREAD_STATE_RUNNING;
  }
}

// a thread that made a higher priority thread ready gives it the baton at once, as the native scheduler does
void preemptFor(OSThread *SELF, std::unique_lock<std::mutex> &LOCK) {
  ThreadState &S = state();
  if (S.SCHEDULER_DEPTH > 0 || S.RUNNER != SELF) {
    return;
  }
  const bool HIGHER = std::any_of(S.READY.begin(), S.READY.end(),
                                  [SELF](OSThread *OTHER) { return OTHER->priority < SELF->priority; });
  if (!HIGHER) {
    return;
  }
  SELF->state = OS_THREAD_STATE_READY;
  S.READY.insert(S.READY.begin(), SELF);
  trace('h', SELF);
  S.RUNNER = nullptr;
  dispatch();
  takeBaton(SELF, LOCK);
}

// the next thread of the same or a higher priority runs, then this one again. when every thread in line has
// yielded since the last change they are only polling, so the baton waits for a change, for a millisecond at most while the
// window thread works and until it is back while it sleeps
void yieldBaton() {
  OSThread *SELF = OSGetCurrentThread();
  ThreadLock GUARD;
  ThreadState &S = state();
  if (S.RUNNER != SELF) {
    return;
  }
  // the count as of the last yield, so a change made since then is not slept through
  const u64 SEEN = S.YIELD_EVENTS;
  if (S.YIELD_EVENTS != S.EVENTS) {
    S.YIELD_EVENTS = S.EVENTS;
    S.YIELD_STREAK = 0;
  } else {
    S.YIELD_STREAK++;
  }
  const auto SAME_OR_HIGHER = [&] {
    return std::any_of(S.READY.begin(), S.READY.end(),
                       [SELF](OSThread *OTHER) { return OTHER->priority <= SELF->priority; });
  };
  if (!SAME_OR_HIGHER() || S.YIELD_STREAK > S.READY.size() + 1) {
    // a thread in line may have yielded in the middle of its work, so each gets one more turn after a millisecond first
    const bool TO_TICK = S.WINDOW_SLEEPING && !S.WAKE_ALL && S.YIELD_STREAK > 2 * (S.READY.size() + 1);
    S.POLLERS++;
    const bool CHANGED = S.POLL.wait_for(GUARD.LOCK, TO_TICK ? POLL_TICK : POLL_SLEEP, [&] { return S.EVENTS != SEEN; });
    S.POLLERS--;
    S.POLL_WAITS++;
    S.TICK_WAITS += TO_TICK;
    S.TICK_TIMEOUTS += TO_TICK && !CHANGED;
  }
  if (!SAME_OR_HIGHER()) {
    return;
  }
  SELF->state = OS_THREAD_STATE_READY;
  S.READY.push_back(SELF);
  if (S.TRACE) {
    S.YIELDED.insert(SELF);
  }
  S.RUNNER = nullptr;
  dispatch();
  takeBaton(SELF, GUARD.LOCK);
}

void unlinkWaiter(OSThread *THREAD) {
  OSThreadQueue *QUEUE = THREAD->queue;
  if (QUEUE == nullptr) {
    return;
  }

  OSThread *PREVIOUS = THREAD->link.prev;
  OSThread *NEXT = THREAD->link.next;
  if (PREVIOUS) {
    PREVIOUS->link.next = NEXT;
  } else {
    QUEUE->head = NEXT;
  }
  if (NEXT) {
    NEXT->link.prev = PREVIOUS;
  } else {
    QUEUE->tail = PREVIOUS;
  }
  THREAD->link = {};
  THREAD->queue = nullptr;
  // a thread outside the baton has no turn to wait for
  if (!scheduled(THREAD)) {
    wake(THREAD);
  }
}

void runThread(OSThread *THREAD, std::shared_ptr<ThreadData> DATA) {
  CURRENT = THREAD;
  bool RUN;
  {
    ThreadLock GUARD;
    SCHEDULED_THREAD = scheduled(THREAD);
    if (SCHEDULED_THREAD) {
      takeBaton(THREAD, GUARD.LOCK);
      RUN = !DATA->CANCELLED;
    } else {
      turnOf(THREAD).wait(GUARD.LOCK, [&] { return THREAD->suspend == 0 || DATA->CANCELLED; });
      RUN = !DATA->CANCELLED;
      if (RUN) {
        THREAD->state = OS_THREAD_STATE_RUNNING;
      }
    }
  }
  void *RESULT = RUN ? DATA->ENTRY(DATA->ARG) : nullptr;
  OSEnableInterrupts();
  {
    ThreadLock GUARD;
    THREAD->val = RESULT;
    THREAD->state = (THREAD->attr & OS_THREAD_ATTR_DETACH) ? 0 : OS_THREAD_STATE_MORIBUND;
    ThreadState &S = state();
    S.THREADS.erase(THREAD);
    S.SCHEDULED.erase(THREAD);
    S.READY.erase(std::remove(S.READY.begin(), S.READY.end(), THREAD), S.READY.end());
    giveUp(THREAD, 'x');
    S.ENDED.notify_all();
    signalChange();
  }
}
}

extern "C" {
void OSInitThreadQueue(OSThreadQueue *QUEUE) {
  ThreadLock GUARD;
  *QUEUE = {};
}

OSThread *OSGetCurrentThread(void) {
  if (CURRENT == nullptr) {
    DEFAULT_THREAD.state = OS_THREAD_STATE_RUNNING;
    DEFAULT_THREAD.attr = OS_THREAD_ATTR_DETACH;
    DEFAULT_THREAD.priority = DEFAULT_THREAD.base = 16;
    CURRENT = &DEFAULT_THREAD;
  }
  return CURRENT;
}

BOOL OSCreateThread(OSThread *THREAD, void *(*ENTRY)(void *), void *ARG, void *STACK, u32 STACK_SIZE,
                    OSPriority PRIORITY, u16 ATTR) {
  if (!THREAD || !ENTRY || PRIORITY < OS_PRIORITY_MIN || PRIORITY > OS_PRIORITY_MAX) {
    return FALSE;
  }

  ThreadLock GUARD;
  ThreadState &S = state();
  if (S.THREADS.count(THREAD)) {
    return FALSE;
  }
  if (S.BATON && !S.SCHEDULING) {
    // the game's main thread creates the first thread and keeps the baton
    OSThread *MAIN = OSGetCurrentThread();
    S.SCHEDULING = true;
    S.SCHEDULED.insert(MAIN);
    S.MAIN = MAIN;
    S.RUNNER = MAIN;
    SCHEDULED_THREAD = true;
    std::puts("fepor: scheduler baton");
    S.ORDINALS[MAIN] = 0;
  } else if (!S.BATON && !S.ANNOUNCED) {
    S.ANNOUNCED = true;
    std::puts("fepor: scheduler parallel");
  }

  const int ORDINAL = static_cast<int>(S.ORDINALS.size());
  S.ORDINALS[THREAD] = ORDINAL;
  std::memset(THREAD, 0, sizeof(*THREAD));
  THREAD->state = OS_THREAD_STATE_READY;
  THREAD->attr = ATTR & OS_THREAD_ATTR_DETACH;
  THREAD->priority = THREAD->base = PRIORITY;
  THREAD->suspend = 1;
  THREAD->val = reinterpret_cast<void *>(static_cast<intptr_t>(-1));
  if (STACK && STACK_SIZE >= sizeof(u32)) {
    THREAD->stackBase = static_cast<u8 *>(STACK);
    THREAD->stackEnd = THREAD->stackBase - STACK_SIZE;
    const u32 MAGIC = OS_THREAD_STACK_MAGIC;
    std::memcpy(THREAD->stackEnd, &MAGIC, sizeof(MAGIC));
  }
  state().THREADS.emplace(THREAD, std::make_shared<ThreadData>(ThreadData{ENTRY, ARG}));
  return TRUE;
}

s32 OSResumeThread(OSThread *THREAD) {
  ThreadLock GUARD;
  auto IT = state().THREADS.find(THREAD);
  if (IT == state().THREADS.end()) {
    return 0;
  }

  s32 PREVIOUS = THREAD->suspend;
  if (THREAD->suspend > 0 && --THREAD->suspend == 0) {
    auto &DATA = IT->second;
    if (!DATA->STARTED) {
      DATA->STARTED = true;
      if (state().SCHEDULING) {
        state().SCHEDULED.insert(THREAD);
      }
      std::thread(runThread, THREAD, DATA).detach();
      makeReady(THREAD);
    } else if (DATA->PARKED) {
      makeReady(THREAD);
    }
    wake(THREAD);
    signalChange();
    OSThread *SELF = OSGetCurrentThread();
    if (scheduled(SELF)) {
      preemptFor(SELF, GUARD.LOCK);
    }
  }
  return PREVIOUS;
}

s32 OSSuspendThread(OSThread *THREAD) {
  ThreadLock GUARD;
  auto IT = state().THREADS.find(THREAD);
  if (IT == state().THREADS.end()) {
    return 0;
  }

  ThreadState &S = state();
  s32 PREVIOUS = THREAD->suspend++;
  auto DATA = IT->second;
  if (THREAD == CURRENT) {
    if (scheduled(THREAD) && !DATA->CANCELLED) {
      DATA->PARKED = true;
      giveUp(THREAD, 'p');
    }
    turnOf(THREAD).wait(GUARD.LOCK, [&] {
      return (THREAD->suspend == 0 || DATA->CANCELLED) && (!scheduled(THREAD) || S.RUNNER == THREAD);
    });
    if (scheduled(THREAD) && THREAD->state != OS_THREAD_STATE_MORIBUND) {
      THREAD->state = OS_THREAD_STATE_RUNNING;
    }
  } else if (scheduled(THREAD)) {
    auto QUEUED = std::find(S.READY.begin(), S.READY.end(), THREAD);
    if (QUEUED != S.READY.end()) {
      S.READY.erase(QUEUED);
      DATA->PARKED = true;
    }
  }
  return PREVIOUS;
}

void OSCancelThread(OSThread *THREAD) {
  ThreadLock GUARD;
  auto IT = state().THREADS.find(THREAD);
  if (IT == state().THREADS.end()) {
    return;
  }

  unlinkWaiter(THREAD);
  IT->second->CANCELLED = true;
  THREAD->state = OS_THREAD_STATE_MORIBUND;
  if (!IT->second->STARTED) {
    state().THREADS.erase(IT);
  } else if (scheduled(THREAD)) {
    makeReady(THREAD, true);
  }
  wake(THREAD);
  state().ENDED.notify_all();
  signalChange();
}

BOOL fepor_thread_cancelled(void) {
  if (CURRENT == nullptr) {
    return FALSE;
  }
  ThreadLock GUARD;
  const auto IT = state().THREADS.find(CURRENT);
  return IT != state().THREADS.end() && IT->second->CANCELLED;
}

void fepor_join_cancelled_thread(OSThread *THREAD) {
  ThreadLock GUARD;
  ThreadState &S = state();
  OSThread *SELF = OSGetCurrentThread();
  const bool HOLDS = scheduled(SELF) && S.RUNNER == SELF;
  if (HOLDS) {
    giveUp(SELF, 'j');
  }
  S.ENDED.wait(GUARD.LOCK, [THREAD] { return state().THREADS.count(THREAD) == 0; });
  if (HOLDS) {
    makeReady(SELF);
    takeBaton(SELF, GUARD.LOCK);
  }
}

void OSSleepThread(OSThreadQueue *QUEUE) {
  OSThread *THREAD = OSGetCurrentThread();
  ThreadLock GUARD;
  auto IT = state().THREADS.find(THREAD);
  if (IT != state().THREADS.end() && IT->second->CANCELLED) {
    return;
  }

  THREAD->queue = QUEUE;
  THREAD->link.prev = QUEUE->tail;
  if (QUEUE->tail) {
    QUEUE->tail->link.next = THREAD;
  } else {
    QUEUE->head = THREAD;
  }
  QUEUE->tail = THREAD;
  THREAD->state = OS_THREAD_STATE_WAITING;

  ThreadState &S = state();
  const bool BATON = scheduled(THREAD);
  if (BATON) {
    giveUp(THREAD, 's');
  }
  turnOf(THREAD).wait(GUARD.LOCK, [&] { return THREAD->queue == nullptr && (!BATON || S.RUNNER == THREAD); });
  if (THREAD->state != OS_THREAD_STATE_MORIBUND) {
    THREAD->state = OS_THREAD_STATE_RUNNING;
  }
}

void OSWakeupThread(OSThreadQueue *QUEUE) {
  ThreadLock GUARD;
  while (QUEUE->head) {
    OSThread *WOKEN = QUEUE->head;
    WOKEN->state = OS_THREAD_STATE_READY;
    unlinkWaiter(WOKEN);
    makeReady(WOKEN);
  }
  signalChange();
  OSThread *SELF = OSGetCurrentThread();
  if (scheduled(SELF)) {
    preemptFor(SELF, GUARD.LOCK);
  }
}

// the GameCube runs the game's threads at one priority and switches only where one blocks or yields, so a
// polling loop costs nothing there. parallel host threads would spin cores instead. while the window thread
// does game work the polling threads keep yielding, which is the timing the frame keyed tests were recorded with.
// while it waits for the next frame, a thread that yields over and over sleeps between yields until another thread
// acts, for at most a millisecond. a thread that sees a change since its last yield starts counting again
void OSYieldThread(void) {
  // a ticked run delivers disc reads at a retrace and when a thread polls, which is where a disc interrupt would
  // reach a loop that waits for a load without waiting for a frame
  if (SCHEDULED_THREAD && INTERRUPTS_ENABLED && fepor_disc_pending() != 0) {
    fepor_disc_settle();
  }
  if (SCHEDULED_THREAD && INTERRUPTS_ENABLED) {
    yieldBaton();
    return;
  }
  const auto NOW = std::chrono::steady_clock::now();
  const u64 EVENTS = state().EVENTS.load();
  if (EVENTS != LAST_EVENTS || NOW - LAST_YIELD > POLL_GAP) {
    LAST_EVENTS = EVENTS;
    POLLS = 0;
  }
  POLLS++;
  LAST_YIELD = NOW;
  if (POLLS <= POLL_SPINS || !INTERRUPTS_ENABLED || !state().WINDOW_SLEEPING.load()) {
    std::this_thread::yield();
    return;
  }
  ThreadLock GUARD;
  state().POLLERS++;
  state().POLL.wait_for(GUARD.LOCK, POLL_SLEEP, [EVENTS] { return state().EVENTS.load() != EVENTS; });
  state().POLLERS--;
}

// the thread that holds the scheduler lock and the address that took it, zero when free
void fepor_lock_owner(unsigned long *TID, void **PC) {
  *TID = state().OWNER_TID.load();
  *PC = state().OWNER_PC.load();
}

// main.c marks the frame wait of the window thread, see OSYieldThread
void fepor_window_sleep(BOOL SLEEPING) {
  state().WINDOW_SLEEPING.store(SLEEPING != FALSE);
  if (!SLEEPING) {
    ThreadLock GUARD;
    signalChange();
  }
}

int fepor_sched_baton(void) {
  return state().BATON;
}

// state a polling thread waits for that changes outside this file, such as the cache entry flags
void fepor_poll_kick(void) {
  // counted even when nobody sleeps yet: a thread on its way to a wait sees it and polls again
  if (state().POLLERS.load() == 0) {
    state().EVENTS++;
    return;
  }
  ThreadLock GUARD;
  signalChange();
}

// a game thread that is about to wait for the host (a frame, a disc read) lets the others run meanwhile
void fepor_blocking_begin(void) {
  if (!SCHEDULED_THREAD || !INTERRUPTS_ENABLED || BLOCKING++ != 0) {
    return;
  }
  ThreadLock GUARD;
  giveUp(OSGetCurrentThread(), 'b');
}

void fepor_blocking_end(void) {
  if (!SCHEDULED_THREAD || !INTERRUPTS_ENABLED || BLOCKING == 0 || --BLOCKING != 0) {
    return;
  }
  OSThread *SELF = OSGetCurrentThread();
  ThreadLock GUARD;
  makeReady(SELF);
  takeBaton(SELF, GUARD.LOCK);
}

// prints who holds the baton and where every game thread waits, for FEPOR_SCHED_LOG
void fepor_sched_dump(void) {
  ThreadState &S = state();
  if (!S.SCHEDULING) {
    return;
  }
  std::unique_lock<std::mutex> LOCK(S.MUTEX, std::try_to_lock);
  if (!LOCK.owns_lock()) {
    std::puts("fepor: sched lock busy");
    return;
  }
  char NAME[160];
  const auto NAME_OF = [&](OSThread *THREAD) -> const char * {
    const ThreadData *DATA = dataOf(THREAD);
    if (THREAD == S.MAIN) {
      return "window";
    }
    if (DATA) {
      fepor_symbol_name(reinterpret_cast<const void *>(DATA->ENTRY), NAME, sizeof(NAME));
      return NAME;
    }
    return "?";
  };
  std::printf("fepor: sched runner %s ready %zu streak %zu events %llu\n", S.RUNNER ? NAME_OF(S.RUNNER) : "none",
              S.READY.size(), S.YIELD_STREAK, static_cast<unsigned long long>(S.EVENTS.load()));
  std::printf("fepor: sched poll waits %llu, to the tick %llu, ran out %llu\n", static_cast<unsigned long long>(S.POLL_WAITS),
              static_cast<unsigned long long>(S.TICK_WAITS), static_cast<unsigned long long>(S.TICK_TIMEOUTS));
  for (OSThread *THREAD : S.SCHEDULED) {
    const ThreadData *DATA = dataOf(THREAD);
    const bool QUEUED = std::find(S.READY.begin(), S.READY.end(), THREAD) != S.READY.end();
    std::printf("fepor: sched thread %s state %u prio %d suspend %d waiting %d ready %d parked %d cancelled %d\n",
                NAME_OF(THREAD), static_cast<unsigned>(THREAD->state), static_cast<int>(THREAD->priority),
                static_cast<int>(THREAD->suspend), THREAD->queue != nullptr, QUEUED, DATA && DATA->PARKED,
                DATA && DATA->CANCELLED);
  }
}

s32 OSDisableScheduler(void) {
  ThreadLock GUARD;
  return state().SCHEDULER_DEPTH++;
}

s32 OSEnableScheduler(void) {
  ThreadLock GUARD;
  return state().SCHEDULER_DEPTH--;
}

BOOL OSDisableInterrupts(void) {
  BOOL PREVIOUS = INTERRUPTS_ENABLED;
  if (PREVIOUS) {
    state().MUTEX.lock();
    INTERRUPTS_ENABLED = false;
#ifdef _WIN32
    NOTE_OWNER(_ReturnAddress());
#endif
  }
  return PREVIOUS;
}

// the same for a thread outside the game that must not wait, FALSE when another one has them off
BOOL fepor_try_interrupts_off(void) {
  if (!INTERRUPTS_ENABLED || !state().MUTEX.try_lock()) {
    return FALSE;
  }
  INTERRUPTS_ENABLED = false;
#ifdef _WIN32
  NOTE_OWNER(_ReturnAddress());
#endif
  return TRUE;
}

BOOL OSEnableInterrupts(void) {
  return OSRestoreInterrupts(TRUE);
}

BOOL OSRestoreInterrupts(BOOL ENABLED) {
  if (!ENABLED) {
    return OSDisableInterrupts();
  }
  BOOL PREVIOUS = INTERRUPTS_ENABLED;
  if (!PREVIOUS) {
    INTERRUPTS_ENABLED = true;
    // the section just ended may have published state a polling thread waits for
    if (state().POLLERS.load() > 0 || (state().SCHEDULING && !SCHEDULED_THREAD)) {
      signalChange();
    }
    CLEAR_OWNER();
    state().MUTEX.unlock();
  }
  return PREVIOUS;
}
}
