#include "m2c/m2c_prelude.h"
#include "game/proto/vm_call_builtin.h"

#include "game/script/vm_record.h"
#include "game/port_rng_trace.h"

#ifdef __MWERKS__
// a script calls a function of the game with the values on top of the stack, and the result takes their place
void VmCallBuiltin(VmBuiltin *CALL) {
  s32 RESULT;

  lbl_80375420->sp -= CALL->argc;
  switch (CALL->argc) {
  case 0:
    RESULT = ((s32 (*)(void))CALL->fn)();
    *lbl_80375420->sp++ = RESULT;
    break;
  case 1:
    RESULT = ((s32 (*)(s32))CALL->fn)(lbl_80375420->sp[0]);
    *lbl_80375420->sp++ = RESULT;
    break;
  case 2:
    RESULT = ((s32 (*)(s32, s32))CALL->fn)(lbl_80375420->sp[0], lbl_80375420->sp[1]);
    *lbl_80375420->sp++ = RESULT;
    break;
  case 3:
    RESULT = ((s32 (*)(s32, s32, s32))CALL->fn)(lbl_80375420->sp[0], lbl_80375420->sp[1], lbl_80375420->sp[2]);
    *lbl_80375420->sp++ = RESULT;
    break;
  case 4:
    RESULT = ((s32 (*)(s32, s32, s32, s32))CALL->fn)(lbl_80375420->sp[0], lbl_80375420->sp[1], lbl_80375420->sp[2], lbl_80375420->sp[3]);
    *lbl_80375420->sp++ = RESULT;
    break;
  case 5:
    RESULT = ((s32 (*)(s32, s32, s32, s32, s32))CALL->fn)(lbl_80375420->sp[0], lbl_80375420->sp[1], lbl_80375420->sp[2], lbl_80375420->sp[3], lbl_80375420->sp[4]);
    *lbl_80375420->sp++ = RESULT;
    break;
  case 6:
    RESULT = ((s32 (*)(s32, s32, s32, s32, s32, s32))CALL->fn)(lbl_80375420->sp[0], lbl_80375420->sp[1], lbl_80375420->sp[2], lbl_80375420->sp[3], lbl_80375420->sp[4], lbl_80375420->sp[5]);
    *lbl_80375420->sp++ = RESULT;
    break;
  case 7:
    RESULT = ((s32 (*)(s32, s32, s32, s32, s32, s32, s32))CALL->fn)(lbl_80375420->sp[0], lbl_80375420->sp[1], lbl_80375420->sp[2], lbl_80375420->sp[3], lbl_80375420->sp[4], lbl_80375420->sp[5], lbl_80375420->sp[6]);
    *lbl_80375420->sp++ = RESULT;
    break;
  case 8:
    RESULT = ((s32 (*)(s32, s32, s32, s32, s32, s32, s32, s32))CALL->fn)(lbl_80375420->sp[0], lbl_80375420->sp[1], lbl_80375420->sp[2], lbl_80375420->sp[3], lbl_80375420->sp[4], lbl_80375420->sp[5], lbl_80375420->sp[6], lbl_80375420->sp[7]);
    *lbl_80375420->sp++ = RESULT;
    break;
  case 9:
    RESULT = ((s32 (*)(s32, s32, s32, s32, s32, s32, s32, s32, s32))CALL->fn)(lbl_80375420->sp[0], lbl_80375420->sp[1], lbl_80375420->sp[2], lbl_80375420->sp[3], lbl_80375420->sp[4], lbl_80375420->sp[5], lbl_80375420->sp[6], lbl_80375420->sp[7], lbl_80375420->sp[8]);
    *lbl_80375420->sp++ = RESULT;
    break;
  }
}
#else
// the builtin's thunk reads the argument words and calls it through its own prototype (see vm_record.h). a
// builtin with no thunk pushes 0
void VmCallBuiltin(VmBuiltin *CALL) {
  s32 RESULT;
  s32 *ARGUMENTS;

  lbl_80375420->sp -= CALL->argc;
  if (CALL->argc < 0 || CALL->argc > 9) {
    return;
  }
  ARGUMENTS = lbl_80375420->sp;
  RESULT = CALL->fn != 0 ? port_vm_natives[CALL->fn - 1].thunk(ARGUMENTS) : 0;
  FEPOR_VM_TRACE(CALL, ARGUMENTS, RESULT);
  *lbl_80375420->sp++ = RESULT;
}
#endif
