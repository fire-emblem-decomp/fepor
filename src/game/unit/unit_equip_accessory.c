#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"

static inline u8 can_wear(Unit802BB9C4 *UNIT, ItemRec *ITEM) {
  if (ITEM->flags & ITEM_ACCESSORY) {
    return UnitQualifiesForItem(UNIT, ITEM);
  }
  return 0;
}

static inline ItemSlot *item_slot(Unit802BB9C4 *UNIT, s32 i) {
  return &(&UNIT->ITEMS[4])[i];
}

// equips the accessory in one of the last four slots, with -1 the first one the unit can wear
ItemSlot *UnitEquipAccessory(Unit802BB9C4 *UNIT, s32 INDEX) {
  s32 i;
  ItemSlot *SLOT;

  UNIT->ITEMS[4].EQUIPPED = 0;
  UNIT->ITEMS[5].EQUIPPED = 0;
  UNIT->ITEMS[6].EQUIPPED = 0;
  UNIT->ITEMS[7].EQUIPPED = 0;
  if (INDEX >= 0) {
    SLOT = item_slot(UNIT, INDEX);
    if (can_wear(UNIT, SLOT->ITEM)) {
      SLOT->EQUIPPED = 1;
      return SLOT;
    }
    return NULL;
  }
  for (i = 0; i < 4; i++) {
    SLOT = item_slot(UNIT, i);
    if (SLOT->ITEM == NULL) {
      break;
    }
    if (can_wear(UNIT, SLOT->ITEM)) {
      SLOT->EQUIPPED = 1;
      return SLOT;
    }
  }
  return NULL;
}
