#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/arena.h"
#include "game/script/vm_record.h"
#include "game/script/vm_result.h"
#include "game/script/vm_empty_text.h"

// starts the script machine, without a script. it gets room for so many global variables and so many script calls
s32 VmInit(s32 GLOBALS, s32 BUILTINS) {
  lbl_80375448 = VM_OK;
  lbl_80375430 = NULL;
  lbl_80375434 = GLOBALS;
  lbl_80375436 = 0;
  lbl_80375438 = ArenaAlloc(GLOBALS * 4, lbl_80270BA0, 0);
  if (lbl_80375438 == NULL) {
    lbl_80375448 = VM_OUT_OF_MEMORY;
    return 0;
  }
  lbl_8037543C = BUILTINS;
  lbl_8037543E = 0;
  lbl_80375440 = ArenaAlloc(BUILTINS * sizeof(VmBuiltin), lbl_80270BA0, 0);
  if (lbl_80375440 == NULL) {
    lbl_80375448 = VM_OUT_OF_MEMORY;
    return 0;
  }
  return 1;
}
