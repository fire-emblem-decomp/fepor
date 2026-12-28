#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_set_equip.h"
#include "game/proto/unit_tst_skill.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_stats.h"

static inline u8 is_filled(ItemSlot *s) {
  return s->ITEM ? 1 : 0;
}

static inline u8 can_ever_wield(Unit802BB9C4 *UNIT, ItemRec *ITEM) {
  if (!(ITEM->flags & ITEM_WEAPON)) {
    return 0;
  }
  if (!UnitQualifiesForItem(UNIT, ITEM)) {
    return 0;
  }
  return 1;
}

static inline u8 can_wield_now(Unit802BB9C4 *UNIT, ItemRec *ITEM) {
  u8 ALLOWED;
  if (!(ITEM->flags & ITEM_WEAPON)) {
    return 0;
  }
  if (ITEM->flags & ITEM_FANG) {
    if (UnitTstSkill((u32 *)UNIT->SKILLS, SID_LYCANTHROPE)) {
      ALLOWED = 1;
    } else {
      ALLOWED = 0;
    }
  } else if (!UNIT->ST.SILENCE) {
    ALLOWED = 1;
  } else if (ITEM->flags & ITEM_MAGIC) {
    ALLOWED = 0;
  } else if (ITEM->flags & ITEM_STAFF) {
    ALLOWED = 0;
  } else if (ITEM->flags & ITEM_MAGSW) {
    ALLOWED = 1;
  } else {
    ALLOWED = 1;
  }
  if (!ALLOWED) {
    return 0;
  }
  if (!UnitQualifiesForItem(UNIT, ITEM)) {
    return 0;
  }
  return 1;
}

static inline ItemSlot *equip_weapon(Unit802BB9C4 *UNIT, s32 INDEX) {
  ItemSlot *SLOT;
  s32 i;
  s32 j;

  if (UnitTstSkill((u32 *)UNIT->SKILLS, SID_ANIMALIZE)) {
    return UnitGetItem(UNIT, 0);
  }
  j = 0;
  do {
    UnitGetItem(UNIT, j)->EQUIPPED = 0;
    j++;
  } while (j < 4);
  if (INDEX >= 0) {
    SLOT = UnitGetItem(UNIT, INDEX);
    if (can_ever_wield(UNIT, SLOT->ITEM)) {
      goto found;
    }
    return NULL;
  }
  for (i = 0; i < 4; i++) {
    SLOT = UnitGetItem(UNIT, i);
    if (!is_filled(SLOT)) {
      break;
    }
    if (can_wield_now(UNIT, SLOT->ITEM)) {
      goto found;
    }
  }
  return NULL;
found:
  SLOT->EQUIPPED = 1;
  return UnitMoveWeaponFirst(UNIT, -1);
}

static inline u8 can_wear(Unit802BB9C4 *UNIT, ItemRec *ITEM) {
  if (ITEM->flags & ITEM_ACCESSORY) {
    return UnitQualifiesForItem(UNIT, ITEM);
  }
  return 0;
}

static inline ItemSlot *item_slot(Unit802BB9C4 *UNIT, s32 i) {
  return &(&UNIT->ITEMS[4])[i];
}

static inline ItemSlot *equip_accessory(Unit802BB9C4 *UNIT, s32 INDEX) {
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
    if (!is_filled(SLOT)) {
      break;
    }
    if (can_wear(UNIT, SLOT->ITEM)) {
      SLOT->EQUIPPED = 1;
      return SLOT;
    }
  }
  return NULL;
}

// equips the item in a slot, or with -1 the first weapon the unit can use now. the equipped weapon moves to the first slot
ItemSlot *UnitSetEquip(Unit802BB9C4 *UNIT, s32 INDEX) {
  if (INDEX < 4) {
    return equip_weapon(UNIT, INDEX);
  }
  return equip_accessory(UNIT, INDEX - 4);
}
