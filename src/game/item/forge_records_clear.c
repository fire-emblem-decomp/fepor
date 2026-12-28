#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"

void ForgeRecordsClear(ForgeRecord *RECORDS) {
  s32 i;
  for (i = 0; i < FORGE_RECORDS; i++) {
    forge_reset(&RECORDS[i]);
  }
}
