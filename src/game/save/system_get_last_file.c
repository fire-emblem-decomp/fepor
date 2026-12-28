#include "m2c/m2c_prelude.h"
#include "game/save/system_record.h"
#include "game/proto/save_functions.h"

// the file that was used last
u8 SystemGetLastFile(const Sys8033BFB8 *RECORD) {
  return RECORD->LAST_FILE;
}
