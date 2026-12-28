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

// 1 when the item is a weapon the unit can use right now
u8 UnitCanWield(Unit802BB9C4 *UNIT, ItemRec *ITEM) {
  if (!(ITEM->flags & ITEM_WEAPON)) {
    return 0;
  }
  if (!allowed_now(UNIT, ITEM->flags)) {
    return 0;
  }
  return UnitQualifiesForItem(UNIT, ITEM) ? 1 : 0;
}
