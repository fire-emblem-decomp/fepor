#include "m2c/m2c_prelude.h"
#include "game/proto/item.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_stats.h"
#include "game/battle/empty_weapon_slot.h"
#include "game/battle/battle_record.h"

u8 UnitStateAllowsItem(Battle8033AEACSide *arg0, ItemRec *arg1);

static inline ItemSlot *weapon_of(Battle8033AEACSide *U) {
  ItemSlot *R;
  if (U->USES_LEFT <= 0) {
    R = &lbl_803754B8;
  } else {
    R = &U->WEAPON;
  }
  return R;
}

static inline u8 min_range(Battle8033AEACSide *U) {
  ItemRec *I = weapon_of(U)->ITEM;
  if (I != NULL) {
    return I->COMBAT[5];
  }
  return 0;
}

static inline u8 max_range(Battle8033AEACSide *U) {
  ItemRec *I = weapon_of(U)->ITEM;
  s32 v;
  if (I != NULL) {
    v = ((u8 (*)(ItemRec *))ItemGetMaxRange)(I);
  } else {
    v = 0;
  }
  return v;
}

// arms a side with a weapon slot, -1 for the equipped one. the weapon counts as none when the opponent is out of its range
// or the unit can't use it, but the side still holds it. distance 0 means any
void BattleSideTakeWeapon(Battle8033AEACSide *SIDE, s32 DISTANCE, s8 SLOT) {
  if (SLOT < 0) {
    SIDE->WEAPON_SLOT = UnitGetEquipWepI(&SIDE->unit);
  } else {
    SIDE->WEAPON_SLOT = SLOT;
  }
  if (SIDE->WEAPON_SLOT < 0) {
    ItemSlotClear(&SIDE->WEAPON);
    ItemSlotClear(&SIDE->HELD);
    return;
  }
  ItemAssign(&SIDE->WEAPON, UnitGetItem(&SIDE->unit, SIDE->WEAPON_SLOT));
  ItemAssign(&SIDE->HELD, UnitGetItem(&SIDE->unit, SIDE->WEAPON_SLOT));
  SIDE->USES_LEFT = SIDE->WEAPON.USES;
  if (DISTANCE != 0) {
    if (min_range(SIDE) > DISTANCE || max_range(SIDE) < DISTANCE) {
      ItemSlotClear(&SIDE->WEAPON);
    }
  }
  if (weapon_of(SIDE)->ITEM != NULL) {
    ItemRec *ITEM = weapon_of(SIDE)->ITEM;
    if (!UnitStateAllowsItem(SIDE, ITEM)) {
      ItemSlotClear(&SIDE->WEAPON);
    }
  }
  if (SIDE->HELD.ITEM != NULL) {
    SIDE->EFFECTIVE_AGAINST |= SIDE->HELD.ITEM->KINDS;
  }
  {
    ItemSlot *ACCESSORY = UnitGetAccessory(&SIDE->unit);
    if (ACCESSORY != NULL && ACCESSORY->ITEM != NULL) {
      SIDE->EFFECTIVE_AGAINST |= ACCESSORY->ITEM->KINDS;
    }
  }
}
