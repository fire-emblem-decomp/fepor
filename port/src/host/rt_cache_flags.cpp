#include <stdint.h>

#ifdef _MSC_VER
#include <intrin.h>
#endif

#include "game/port_runtime.h"

// cache entry flags are updated by the game thread, the cache thread and the DVD thread at once on the host.
// the GameCube runs them at one priority, so no other thread can land between a flag's read and write
extern "C" void port_cache_flags_set(volatile uint16_t *FLAGS, uint16_t MASK) {
#ifdef _MSC_VER
  _InterlockedOr16(reinterpret_cast<volatile short *>(FLAGS), static_cast<short>(MASK));
#else
  __atomic_fetch_or(FLAGS, MASK, __ATOMIC_SEQ_CST);
#endif
  fepor_poll_kick();
}

extern "C" void port_cache_flags_clear(volatile uint16_t *FLAGS, uint16_t MASK) {
#ifdef _MSC_VER
  _InterlockedAnd16(reinterpret_cast<volatile short *>(FLAGS), static_cast<short>(~MASK));
#else
  __atomic_fetch_and(FLAGS, static_cast<uint16_t>(~MASK), __ATOMIC_SEQ_CST);
#endif
  fepor_poll_kick();
}
