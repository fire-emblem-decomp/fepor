#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/proto/item_functions.h"

s32 ForgeRecordSetMight(ForgeRecord *RECORDS, s32 NUMBER, s8 MIGHT) {
  RECORDS[NUMBER - 1].MIGHT = MIGHT;
  return forge_number_after_change(RECORDS, NUMBER);
}
