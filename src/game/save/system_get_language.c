#include "m2c/m2c_prelude.h"
#include "game/save/system_record.h"
#include "game/proto/save_functions.h"

u8 SystemGetLanguage(const Sys8033BFB8 *RECORD) {
  return RECORD->lang;
}
