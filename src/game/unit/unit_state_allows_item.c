#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/unit/unit_record.h"

// 1 when the unit's state allows the item: fangs need beast form, and silence forbids magic and staves
u8 UnitStateAllowsItem(Unit802BB9C4 *UNIT, ItemRec *ITEM) {
  u64 FLAGS = ITEM->flags;

  if (FLAGS & ITEM_FANG) {
    return UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE) != 0;
  }
  if (!UNIT->ST.SILENCE) {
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
