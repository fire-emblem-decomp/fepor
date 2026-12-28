#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"

s32 ForgeRecordGetMight(ForgeRecord *RECORDS, s32 NUMBER) {
  return (s8)RECORDS[NUMBER - 1].MIGHT;
}
