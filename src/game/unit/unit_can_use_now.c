#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"

#include "game/item/item_record.h"

static inline u8 allowed_now(Unit802BB9C4 *UNIT, u64 FLAGS) {
  if (FLAGS & ITEM_FANG) {
    if (UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE)) {
      return 1;
    }
    return 0;
  }
  if (UNIT->ST.SILENCE == 0) {
    return 1;
  }
  if (FLAGS & ITEM_MAGIC) {
    return 0;
  }
  if (FLAGS & ITEM_STAFF) {
    return 0;
  }
  if (FLAGS & ITEM_MAGSW) {
    return 1;
  }
  return 1;
}

static inline u8 can_wield(u8 *RECORD, ItemRec *ITEM) {
  if (!(ITEM->flags & ITEM_WEAPON)) {
    return 0;
  }
  if (!allowed_now((Unit802BB9C4 *)RECORD, ITEM->flags)) {
    return 0;
  }
  if (!UnitQualifiesForItem((Unit802BB9C4 *)RECORD, ITEM)) {
    return 0;
  }
  return 1;
}

static inline u8 can_cast(u8 *RECORD, ItemRec *ITEM) {
  if (!(ITEM->flags & ITEM_STAFF)) {
    return 0;
  }
  if (!allowed_now((Unit802BB9C4 *)RECORD, ITEM->flags)) {
    return 0;
  }
  if (!UnitQualifiesForItem((Unit802BB9C4 *)RECORD, ITEM)) {
    return 0;
  }
  return 1;
}

static inline u8 can_consume(u8 *RECORD, ItemRec *ITEM) {
  if (!(ITEM->flags & ITEM_TOOL)) {
    return 0;
  }
  if (ITEM->flags & ITEM_INFINITY) {
    return 0;
  }
  return 1;
}

static inline u8 can_wear(u8 *RECORD, ItemRec *ITEM) {
  if (!(ITEM->flags & ITEM_ACCESSORY)) {
    return 0;
  }
  return UnitQualifiesForItem((Unit802BB9C4 *)RECORD, ITEM);
}

static inline u8 can_use_weapon(u8 *RECORD, ItemRec *ITEM) {
  if (ITEM->flags & ITEM_WEAPON) {
    return can_wield(RECORD, ITEM);
  }
  if (ITEM->flags & ITEM_STAFF) {
    return can_cast(RECORD, ITEM);
  }
  return 0;
}

static inline u8 can_use_item(u8 *RECORD, ItemRec *ITEM) {
  if (ITEM->flags & ITEM_TOOL) {
    return can_consume(RECORD, ITEM);
  }
  if (ITEM->flags & ITEM_ACCESSORY) {
    return can_wear(RECORD, ITEM);
  }
  return 0;
}

// 1 when the unit can wield, cast or wear the item in its present state, or consume it. UnitCanUseIt also asks whether a tool has
// an effect here
u8 UnitCanUseNow(u8 *RECORD, ItemRec *ITEM) {
  if (ITEM->flags & (ITEM_WEAPON | ITEM_STAFF)) {
    return can_use_weapon(RECORD, ITEM);
  }
  if (ITEM->flags & (ITEM_TOOL | ITEM_ACCESSORY)) {
    return can_use_item(RECORD, ITEM);
  }
  return 0;
}
