#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"

// empties a thread, its stack stays
void VmClearThread(VmThread *THREAD) {
  THREAD->sp = THREAD->base;
  THREAD->GLOBALS = 0;
  THREAD->LOCALS = 0;
  THREAD->pc = 0;
  THREAD->func = 0;
  THREAD->halt = 0;
}
