#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/item_functions.h"
#include "game/map/game_state.h"
#include "game/map/mind_ids.h"
static inline void collect_keys(u8 *FLAGS, Unit802BB9C4 *UNIT, s32 *INDEX) {
  s32 MASK;
  u8 KIND;

  MASK = 0;

  if (UnitTstSkill(UNIT->SKILLS, SID_KEY0)) {
    *FLAGS = OPENS_FREE;
    return;
  }
  if (UnitTstSkill(UNIT->SKILLS, SID_KEY50)) {
    if (lbl_8033A708.GOLD < 50) {
      MASK |= OPENS_NO_GOLD;
    } else {
      *FLAGS = OPENS_FOR_GOLD;
      return;
    }
  }
  for (*INDEX = 0; *INDEX < 4; (*INDEX)++) {
    ItemRec *ITEM = (&UNIT->ITEMS[4])[*INDEX].ITEM;
    if (ITEM == NULL) {
      break;
    }
    KeyGetKind(&KIND, (uptr)ITEM);
    MASK |= KIND;
  }
  *FLAGS = MASK;
}

// collects what a unit can open: the OPENS bits of its keys, or that it needs none
void UnitGetKeyKinds(u8 *FLAGS, Unit802BB9C4 *UNIT) {
  s32 i;
  collect_keys(FLAGS, UNIT, &i);
}
