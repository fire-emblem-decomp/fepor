#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"

// the colour of the light behind a forged weapon
GXColor *ForgeRecordGetColor(ForgeRecord *RECORDS, u32 NUMBER) {
  return &RECORDS[NUMBER - 1].COLOR;
}
