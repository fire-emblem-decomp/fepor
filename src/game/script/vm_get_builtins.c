#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/script/vm_result.h"
#include "game/script/vm_record.h"

// the script calls of the game and how many they are, for the debug list
void VmGetBuiltins(VmBuiltin **BUILTINS, s16 *COUNT) {
  *BUILTINS = lbl_80375440;
  *COUNT = lbl_8037543E;
}
