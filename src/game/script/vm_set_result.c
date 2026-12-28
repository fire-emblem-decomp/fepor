#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/script/vm_result.h"

// how the last call into the script machine went (VmResult)
void VmSetResult(s32 RESULT) {
  lbl_80375448 = RESULT;
}
