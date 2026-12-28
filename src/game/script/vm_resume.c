#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/vm_run.h"
#include "game/script/vm_stack.h"

// the main thread goes on, to the end of its script or to the next stop. returns the last value
s32 VmResume(void) {
  lbl_80375420 = lbl_80375444;
  VmRun(lbl_80375444);
  return pop_result();
}
