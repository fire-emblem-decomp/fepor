#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"

// holds a rank value within what the unit's class and skills allow, by the rules of UnitGetWeaponRank
u8 UnitLimitWeaponRank(Unit802BB9C4 *UNIT, u8 KIND, u8 RANK) {
  if (KIND != ITEM_KIND_ROD || !UnitTstSkill(UNIT->SKILLS, SID_EQRD)) {
    if (UNIT->CLASS->RANK[KIND] == 0) {
      switch (KIND) {
      case ITEM_KIND_SWORD:
        if (!UnitTstSkill(UNIT->SKILLS, SID_EQSW)) {
          return 0;
        }
        break;
      case ITEM_KIND_LANCE:
        if (!UnitTstSkill(UNIT->SKILLS, SID_EQLA)) {
          return 0;
        }
        break;
      case ITEM_KIND_AXE:
        if (!UnitTstSkill(UNIT->SKILLS, SID_EQAX)) {
          return 0;
        }
        break;
      case ITEM_KIND_BOW:
        if (!UnitTstSkill(UNIT->SKILLS, SID_EQBW)) {
          return 0;
        }
        break;
      case ITEM_KIND_ROD:
        if (!UnitTstSkill(UNIT->SKILLS, SID_EQRD)) {
          return 0;
        }
        break;
      }
    }
    if (UnitTstSkill(UNIT->SKILLS, SID_HIGHER)) {
      if (RANK > WEAPON_RANK_S) {
        RANK = WEAPON_RANK_S;
      }
      return RANK;
    }
  }
  if (RANK > WEAPON_RANK_B) {
    RANK = WEAPON_RANK_B;
  }
  return RANK;
}
