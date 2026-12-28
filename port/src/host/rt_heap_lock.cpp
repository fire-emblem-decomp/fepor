#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>

// see include/game/port_heap_lock.h. FEPOR_HEAP_LOCK=0 turns the lock off, to show that the baton scheduler alone keeps
// the allocator lists intact. the counters show how often two threads wanted the allocator at once, which is the
// moment a missing lock corrupts a list
namespace {
std::mutex HEAP_MUTEX;
std::atomic<unsigned long long> SECTIONS{0};
// a thread had to wait for the lock
std::atomic<unsigned long long> CONTENDED{0};
// a thread entered while another was inside, only counted with the lock off
std::atomic<unsigned long long> OVERLAPPED{0};
std::atomic<int> INSIDE{0};

bool lockEnabled() {
  static const bool ENABLED = [] {
    const char *VALUE = std::getenv("FEPOR_HEAP_LOCK");
    return !VALUE || std::strcmp(VALUE, "0") != 0;
  }();
  return ENABLED;
}
}  // namespace

extern "C" void port_heap_lock(void) {
  SECTIONS++;
  if (lockEnabled()) {
    if (!HEAP_MUTEX.try_lock()) {
      CONTENDED++;
      HEAP_MUTEX.lock();
    }
  } else if (INSIDE.fetch_add(1) != 0) {
    OVERLAPPED++;
  }
}

extern "C" void port_heap_unlock(void) {
  if (lockEnabled()) {
    HEAP_MUTEX.unlock();
  } else {
    INSIDE--;
  }
}

extern "C" void port_heap_lock_report(void) {
  std::printf("fepor: heap lock %s sections %llu contended %llu overlapped %llu\n", lockEnabled() ? "on" : "off",
              SECTIONS.load(), CONTENDED.load(), OVERLAPPED.load());
}
