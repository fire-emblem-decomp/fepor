#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"

#include "game/script/dialog_default.h"

// script call DialogSetDefault: which answer the cursor is on when a question opens
void vm_DialogSetDefault(s8 arg0) {
  lbl_80375089 = arg0;
}
