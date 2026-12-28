#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/data_reader.h"

// a word that is a count, the data has to be there
s32 DataReadCount(u8 **DATA) {
  return read_count(DATA);
}
