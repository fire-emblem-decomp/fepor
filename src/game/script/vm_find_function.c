#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/ident_base.h"
#include "game/script/vm_record.h"
#include "game/script/vm_argument_count.h"
#include "game/script/vm_result.h"

// the game calls a function of a script in three steps: this one finds it by its name, VmPushArgument takes the arguments and
// VmCallFound runs it
s32 VmFindFunction(void *NAME) {
  uptr FUNCTION;

  lbl_80375420 = lbl_80375444;
  lbl_8037542C = lbl_80375444->sp;
  FUNCTION = (sptr)IdentFind(NAME);
  lbl_80375424 = (VmFunc *)FUNCTION;
  if (FUNCTION == 0U) {
    VmSetResult(VM_NO_FUNCTION);
    return 0;
  }
  lbl_80375428 = 0;
  return 1;
}
