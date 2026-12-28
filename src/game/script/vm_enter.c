#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/script/vm_stack.h"

// lets a thread go on in another function, the main thread for NULL. the arguments are on its stack already
void VmEnter(VmThread *THREAD, VmFunc *FUNCTION) {
  // the same as enter, whose code comes out with other registers here
  s32 *GLOBALS;
  s32 *LOCALS;
  s32 i;
  if (THREAD == NULL) {
    THREAD = lbl_80375444;
  }
  GLOBALS = lbl_80375438 + PORT_PTR(VmMod, FUNCTION->mod)->FIRST_GLOBAL;
  LOCALS = THREAD->sp - FUNCTION->nargs;
  THREAD->sp = LOCALS + FUNCTION->nlocals;
  for (i = FUNCTION->nargs; i < FUNCTION->nlocals; i++) {
    LOCALS[i] = 0;
  }
  lbl_80375420 = THREAD;
  push(PORT_VMW(THREAD->pc));
  push(PORT_VMW(THREAD->func));
  push(PORT_VMW(THREAD->GLOBALS));
  push(PORT_VMW(THREAD->LOCALS));
  THREAD->pc = PORT_GADDR(u8 *, FUNCTION->code);
  THREAD->func = FUNCTION;
  THREAD->GLOBALS = GLOBALS;
  THREAD->LOCALS = LOCALS;
}
