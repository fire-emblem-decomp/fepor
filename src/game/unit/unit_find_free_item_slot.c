#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"

// the first free slot among the last four, -1 without one
s32 UnitFindFreeItemSlot(Unit802BB9C4 *UNIT) {
  s32 i;

  for (i = 0; i < 4; i++) {
    if (UNIT->ITEMS[4 + i].ITEM == NULL) {
      return i;
    }
  }
  return -1;
}
