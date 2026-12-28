#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/script/vm_record.h"
#include "game/script/vm_argument_count.h"

// one more argument for the function that VmFindFunction found
void VmPushArgument(uptr VALUE) {
  *lbl_80375420->sp++ = VALUE;
  lbl_80375428++;
}
