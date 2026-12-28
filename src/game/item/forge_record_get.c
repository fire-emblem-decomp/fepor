#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"

ForgeRecord *ForgeRecordGet(ForgeRecord *RECORDS, s32 NUMBER) {
  return &RECORDS[NUMBER - 1];
}
