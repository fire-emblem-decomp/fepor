#include "m2c/m2c_prelude.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_functions.h"

static inline u8 can_use(Unit802BB9C4 *UNIT, ItemRec *ITEM, u64 CLASS_FLAG) {
  u8 ALLOWED = 1;
  // signed read, an unsigned flags field changes the code
  if (!((s64)ITEM->flags & CLASS_FLAG)) {
    return 0;
  }
  if (ITEM->flags & ITEM_FANG) {
    if (UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE)) {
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
  }
  if (!ALLOWED) {
    return 0;
  }
  if (!UnitQualifiesForItem(UNIT, ITEM)) {
    return 0;
  }
  return 1;
}

// 1 when the item is a weapon or a staff the unit can use right now
u8 UnitCanWieldOrCast(Unit802BB9C4 *UNIT, ItemRec *ITEM) {
  if (ITEM->flags & ITEM_WEAPON) {
    return can_use(UNIT, ITEM, 1);
  }
  if (ITEM->flags & ITEM_STAFF) {
    return can_use(UNIT, ITEM, 4);
  }
  return 0;
}
