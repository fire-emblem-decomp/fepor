#include "m2c/m2c_prelude.h"
#include "game/proto/unit_has_no_items.h"
#pragma cplusplus on
#include "game/proto/unit_has_no_items.h"
#include "game/proto/unit_stats.h"
extern "C" {

static inline s32 free_weapon_slot(Unit802BB9C4 *UNIT) {
  s32 i;
  for (i = 0; i < 4; i++) {
    if (UnitGetItem(UNIT, i)->ITEM == NULL) {
      return i;
    }
  }
  return -1;
}

static inline s32 free_item_slot(Unit802BB9C4 *UNIT) {
  if (UNIT->ITEMS[4].ITEM == NULL) {
    return 0;
  }
  if (UNIT->ITEMS[5].ITEM == NULL) {
    return 1;
  }
  if (UNIT->ITEMS[6].ITEM == NULL) {
    return 2;
  }
  if (UNIT->ITEMS[7].ITEM == NULL) {
    return 3;
  }
  return -1;
}

// true when the unit carries nothing
bool UnitHasNoItems(void *UNIT) {
  return free_weapon_slot((Unit802BB9C4 *)UNIT) == 0 && free_item_slot((Unit802BB9C4 *)UNIT) == 0;
}
}
