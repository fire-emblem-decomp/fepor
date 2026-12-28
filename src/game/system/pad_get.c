#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/pad_record.h"

// one of the four controllers
Pad802F9918 *PadGet(s32 PORT) {
  return &PAD_RECORDS[PORT];
}
