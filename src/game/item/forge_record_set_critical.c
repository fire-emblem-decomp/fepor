#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/proto/item_functions.h"

s32 ForgeRecordSetCritical(ForgeRecord *RECORDS, s32 NUMBER, s8 CRITICAL) {
  RECORDS[NUMBER - 1].CRITICAL = CRITICAL;
  return forge_number_after_change(RECORDS, NUMBER);
}
