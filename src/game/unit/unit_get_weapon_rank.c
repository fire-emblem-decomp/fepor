#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"

// a unit's rank in one kind of weapon, 0 when its class and skills don't allow the kind. b is the limit before a promotion
u8 UnitGetWeaponRank(Unit802BB9C4 *UNIT, s32 KIND_ARG) {
  u8 RANK;
  u8 KIND = KIND_ARG;
  RANK = UNIT->RANK[KIND];

  if (KIND != ITEM_KIND_ROD || !UnitTstSkill(UNIT->SKILLS, SID_EQRD)) {
    if (UNIT->CLASS->RANK[KIND] == 0) {
      switch ((u8)KIND_ARG) {
      case ITEM_KIND_SWORD:
        if (!UnitTstSkill(UNIT->SKILLS, SID_EQSW)) {
          RANK = 0;
          goto end;
        }
        break;
      case ITEM_KIND_LANCE:
        if (!UnitTstSkill(UNIT->SKILLS, SID_EQLA)) {
          RANK = 0;
          goto end;
        }
        break;
      case ITEM_KIND_AXE:
        if (!UnitTstSkill(UNIT->SKILLS, SID_EQAX)) {
          RANK = 0;
          goto end;
        }
        break;
      case ITEM_KIND_BOW:
        if (!UnitTstSkill(UNIT->SKILLS, SID_EQBW)) {
          RANK = 0;
          goto end;
        }
        break;
      case ITEM_KIND_ROD:
        if (!UnitTstSkill(UNIT->SKILLS, SID_EQRD)) {
          RANK = 0;
          goto end;
        }
        break;
      }
    }
    if (UnitTstSkill(UNIT->SKILLS, SID_HIGHER)) {
      if (RANK > WEAPON_RANK_S) {
        RANK = WEAPON_RANK_S;
      }
      goto end;
    }
  }
  if (RANK > WEAPON_RANK_B) {
    RANK = WEAPON_RANK_B;
  }
end:
  return RANK;
}
