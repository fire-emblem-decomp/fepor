#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/save/system_record.h"

// script call GetLanguage
u8 vm_GetLanguage(void) {
  return SYSTEM_RECORD.lang;
}
