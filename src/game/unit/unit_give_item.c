#include "m2c/m2c_prelude.h"
#include "game/proto/item.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_stats.h"
#include "game/item/item_slot.h"

static inline s32 free_item_slot(Unit802BB9C4 *UNIT) {
  s32 i;
  for (i = 0; i < 4; i++) {
    if (!UNIT->ITEMS[4 + i].ITEM) return i;
  }
  return -1;
}

static inline s32 free_weapon_slot(Unit802BB9C4 *UNIT) {
  s32 i;
  for (i = 0; i < 4; i++) {
    if (UnitGetItem(UNIT, i)->ITEM == 0) return i;
  }
  return -1;
}

// gives the unit an item in the first free slot of its half, 0 when there is none. a unit without an equipped weapon equips
// it
s32 UnitGiveItem(Unit802BB9C4 *UNIT, ItemSlot *ITEM) {
  ItemSlot *SLOT;
  s32 WEAPON_INDEX;
  s32 ITEM_INDEX;

  if (ITEM->ITEM->flags & (ITEM_WEAPON | ITEM_STAFF)) {
    WEAPON_INDEX = free_weapon_slot(UNIT);
    if (WEAPON_INDEX < 0) return 0;
    SLOT = UnitGetItem(UNIT, WEAPON_INDEX);
  } else {
    ITEM_INDEX = free_item_slot(UNIT);
    if (ITEM_INDEX < 0) return 0;
    SLOT = &UNIT->ITEMS[4] + ITEM_INDEX;
  }
  ItemAssign(SLOT, ITEM);
  SLOT->EQUIPPED = 0;
  UnitEquipIfUnarmed(UNIT, SLOT);
  return 1;
}
