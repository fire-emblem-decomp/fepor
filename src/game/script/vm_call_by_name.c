#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/vm_call_builtin.h"
#include "game/script/vm_stack.h"

// a script calls a function by its name: one of a loaded script or a script call of the game. a name that nobody knows gives 0
void VmCallByName(void) {
  s32 NAME;
  s32 ARGUMENTS;
  VmFunc *FUNCTION;

  NAME = (s8)*lbl_80375420->pc++ * 256;
  NAME += *lbl_80375420->pc++;
  FUNCTION = IdentFind(PORT_GADDR(const char *, PORT_PTR(VmMod, lbl_80375420->func->mod)->STRINGS + NAME));
  ARGUMENTS = (s8)*lbl_80375420->pc++;
  if (FUNCTION == NULL) {
    lbl_80375420->sp -= ARGUMENTS;
    push(0);
    VmSetResult(0);
    return;
  }
  if (PORT_PTR(VmMod, FUNCTION->mod) == NULL) {
    VmCallBuiltin((VmBuiltin *)FUNCTION);
    return;
  }
  enter(lbl_80375420, FUNCTION);
}
