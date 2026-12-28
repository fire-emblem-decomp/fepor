#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/proto/item_functions.h"

s32 ForgeRecordSetHit(ForgeRecord *RECORDS, s32 NUMBER, s8 HIT) {
  RECORDS[NUMBER - 1].HIT = HIT;
  return forge_number_after_change(RECORDS, NUMBER);
}
