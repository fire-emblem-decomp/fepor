#include "m2c/m2c_prelude.h"
#include "game/proto/item.h"
#include "game/battle/empty_weapon_slot.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_stats.h"
#include "game/battle/battle_record.h"
#include "game/proto/unit_functions.h"

static inline ItemSlot *weapon_of(Battle8033AEACSide *U) {
  ItemSlot *R;
  if (U->USES_LEFT <= 0) {
    R = &lbl_803754B8;
  } else {
    R = &U->WEAPON;
  }
  return R;
}

// arms a side with an item that is in none of its slots
void BattleSideArmWithItem(Battle8033AEACSide *SIDE, u8 *ITEM_DATA) {
  ItemSlot *ACCESSORY;

  SIDE->WEAPON_SLOT = -1;
  ItemAssign(&SIDE->WEAPON, (ItemSlot *)ITEM_DATA);
  ItemAssign(&SIDE->HELD, (ItemSlot *)ITEM_DATA);
  SIDE->USES_LEFT = ((ItemSlot *)ITEM_DATA)->USES;
  SIDE->EFFECTIVE_AGAINST = 0;
  if (weapon_of(SIDE)->ITEM != NULL) {
    ItemRec *I = weapon_of(SIDE)->ITEM;
    if (!UnitStateAllowsItem((Unit802BB9C4 *)SIDE, I)) {
      ItemSlotClear(&SIDE->WEAPON);
    }
  }
  if (SIDE->HELD.ITEM != NULL) {
    SIDE->EFFECTIVE_AGAINST |= SIDE->HELD.ITEM->KINDS;
  }
  ACCESSORY = UnitGetAccessory(&SIDE->unit);
  if (ACCESSORY != NULL && ACCESSORY->ITEM != NULL) {
    SIDE->EFFECTIVE_AGAINST |= ACCESSORY->ITEM->KINDS;
  }
}
