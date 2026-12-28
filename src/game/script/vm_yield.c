#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/script/vm_record.h"

// the script of the main thread stops behind the call it is in. script calls that take their time do this
void VmYield(void) {
  lbl_80375444->halt = 1;
}
