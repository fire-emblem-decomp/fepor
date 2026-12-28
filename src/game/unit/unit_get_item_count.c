#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
// how many of the last four slots are in use, those for tools and accessories
u8 UnitGetItemCount(u8 *RECORD) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)RECORD;
  u8 COUNT;
  s32 i;

  COUNT = 0;
  for (i = 0; i < 4; i++) {
    if (UNIT->ITEMS[i + 4].ITEM != 0) {
      COUNT++;
    }
  }
  return COUNT;
}
