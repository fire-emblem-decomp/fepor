#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/item.h"
#pragma cplusplus on
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"

static inline bool allowed_now(Unit802BB9C4 *UNIT, ItemRec *ITEM) {
  u64 FLAGS = ITEM->flags;
  if (FLAGS & ITEM_FANG) {
    if (UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE)) {
      return true;
    }
    return false;
  }
  if (!UNIT->ST.SILENCE) {
    return true;
  }
  if (FLAGS & ITEM_MAGIC) {
    return false;
  }
  if (FLAGS & ITEM_STAFF) {
    return false;
  }
  if (FLAGS & ITEM_MAGSW) {
    return true;
  }
  return true;
}

static inline bool can_cast(Unit802BB9C4 *UNIT, ItemRec *ITEM) {
  if (!(ITEM->flags & ITEM_STAFF)) {
    return false;
  }
  if (!allowed_now(UNIT, ITEM)) {
    return false;
  }
  if (!UnitQualifiesForItem(UNIT, ITEM)) {
    return false;
  }
  return true;
}

// 1 when the unit can use the staff and there is someone or something to use it on
extern "C" s32 UnitCanUseStaff(Unit802BB9C4 *UNIT, ItemRec *ITEM) {
  if (can_cast(UNIT, ITEM) == false) {
    return 0;
  }
  return ItemIsUseful(UNIT, (char **)ITEM);
}
