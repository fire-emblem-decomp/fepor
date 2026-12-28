#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"

// the number of a new record, 0 when all of them are in use
s32 ForgeRecordNew(ForgeRecord *RECORDS) {
  s32 i;
  for (i = 0; i < FORGE_RECORDS; i++) {
    if (RECORDS[i].USED == 0) {
      RECORDS[i].USED = 1;
      return i + 1;
    }
  }
  return 0;
}
