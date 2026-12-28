#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/proto/item_functions.h"
#pragma use_lmw_stmw on

s32 ForgeRecordCopy(ForgeRecord *RECORDS, s32 NUMBER, const ForgeRecord *FROM) {
  RECORDS[NUMBER - 1] = *FROM;
  return forge_number_after_change(RECORDS, NUMBER);
}
