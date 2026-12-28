#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/item.h"
#include "game/proto/unit_stats.h"

// 1 when a weapon made against the kinds in the mask is effective against the unit. an accessory can protect it from all
// kinds, from the one against fliers or from the one against laguz
u8 UnitIsWeakTo(Unit802BB9C4 *UNIT, u16 *AGAINST) {
  u16 LEFT;
  void *ACCESSORY;

  if ((*AGAINST & CLASS_IS_BOSS) && UnitTstSkill(UNIT->SKILLS, SID_BOSS)) {
    return 1;
  }
  if ((*AGAINST & CLASS_IS_FINAL) && UnitTstSkill(UNIT->SKILLS, SID_FINAL)) {
    return 1;
  }
  LEFT = *AGAINST;
  ACCESSORY = UnitGetAccessory(UNIT);
  if (ACCESSORY != NULL && (*ItemGetFlags(ACCESSORY) & ITEM_SFXSEAL)) {
    return 0;
  }
  if (ACCESSORY != NULL && (*ItemGetFlags(ACCESSORY) & ITEM_SKYSFXSEAL)) {
    LEFT &= ~CLASS_IS_FLIER;
  }
  if (ACCESSORY != NULL && (*ItemGetFlags(ACCESSORY) & ITEM_LYCSFXSEAL)) {
    LEFT &= ~CLASS_IS_LAGUZ;
  }
  return (UNIT->CLASS->KINDS & LEFT) != 0;
}
