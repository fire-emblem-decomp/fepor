#include <dolphin/dolphin.h>

// see include/game/port_irq_lock.h
namespace {
constexpr int MAX_DEPTH = 16;
thread_local BOOL LEVELS[MAX_DEPTH];
thread_local int DEPTH = 0;
}  // namespace

extern "C" void port_irq_lock(void) {
  const BOOL LEVEL = OSDisableInterrupts();
  if (DEPTH < MAX_DEPTH) LEVELS[DEPTH++] = LEVEL;
}

extern "C" void port_irq_unlock(void) {
  if (DEPTH > 0) OSRestoreInterrupts(LEVELS[--DEPTH]);
}
