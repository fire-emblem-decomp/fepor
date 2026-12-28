#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/vm_run.h"
#include "game/script/vm_stack.h"

// the same for any thread
s32 VmResumeThread(void *THREAD) {
  lbl_80375420 = THREAD;
  VmRun(THREAD);
  return pop_result();
}
