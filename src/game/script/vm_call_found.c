#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/vm_run.h"
#include "game/proto/vm_call_builtin.h"
#include "game/script/vm_result.h"
#include "game/script/vm_stack.h"

// calls the function that VmFindFunction found, a script call of the game or one of a script. returns its result
s32 VmCallFound(void) {
  VmSetResult(VM_OK);
  if (lbl_80375424 == NULL) {
    lbl_80375420->sp = lbl_8037542C;
    VmSetResult(VM_NO_FUNCTION);
    return 0;
  }
  if (PORT_PTR(VmMod, lbl_80375424->mod) == NULL) {
    VmCallBuiltin((VmBuiltin *)lbl_80375424);
    return pop_result();
  }
  enter(lbl_80375420, lbl_80375424);
  VmRun(lbl_80375420);
  return pop_result();
}
