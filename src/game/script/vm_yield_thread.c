#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"

// the same for any thread
void VmYieldThread(VmThread *THREAD) {
  THREAD->halt = 1;
}
