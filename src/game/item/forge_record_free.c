#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"

void ForgeRecordFree(ForgeRecord *RECORDS, s32 NUMBER) {
  forge_reset(&RECORDS[NUMBER - 1]);
}
