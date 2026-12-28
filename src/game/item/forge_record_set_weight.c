#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/proto/item_functions.h"

s32 ForgeRecordSetWeight(ForgeRecord *RECORDS, s32 NUMBER, s8 WEIGHT) {
  RECORDS[NUMBER - 1].WEIGHT = WEIGHT;
  return forge_number_after_change(RECORDS, NUMBER);
}
