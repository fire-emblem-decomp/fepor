#include "m2c/m2c_prelude.h"
#include "game/proto/item.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#pragma use_lmw_stmw on

static inline void cap_rank(Unit802BB9C4 *UNIT, u8 KIND, u8 *RANK) {
  if (KIND != ITEM_KIND_ROD || !UnitTstSkill(UNIT->SKILLS, SID_EQRD)) {
    if (UNIT->CLASS->RANK[KIND] == 0) {
      switch (KIND) {
      case ITEM_KIND_SWORD:
        if (!UnitTstSkill(UNIT->SKILLS, SID_EQSW)) {
          *RANK = 0;
          return;
        }
        break;
      case ITEM_KIND_LANCE:
        if (!UnitTstSkill(UNIT->SKILLS, SID_EQLA)) {
          *RANK = 0;
          return;
        }
        break;
      case ITEM_KIND_AXE:
        if (!UnitTstSkill(UNIT->SKILLS, SID_EQAX)) {
          *RANK = 0;
          return;
        }
        break;
      case ITEM_KIND_BOW:
        if (!UnitTstSkill(UNIT->SKILLS, SID_EQBW)) {
          *RANK = 0;
          return;
        }
        break;
      case ITEM_KIND_ROD:
        if (!UnitTstSkill(UNIT->SKILLS, SID_EQRD)) {
          *RANK = 0;
          return;
        }
        break;
      }
    }
    if (UnitTstSkill(UNIT->SKILLS, SID_HIGHER)) {
      if (*RANK > WEAPON_RANK_S) {
        *RANK = WEAPON_RANK_S;
      }
      return;
    }
  }
  if (*RANK > WEAPON_RANK_B) {
    *RANK = WEAPON_RANK_B;
  }
}

#pragma opt_common_subs off
// adds the rank experience of one use of a weapon. only one weapon can reach s, another one stops below it. returns 1 when
// the letter changed
s32 UnitAddWeaponExp(Unit802BB9C4 *UNIT, ItemRec *ITEM) {
  u8 KIND;
  u8 RANK;
  s32 SUM;
  s32 OLD_LETTER;
  s32 NEW;
  s32 OLD;
  KIND = ITEM->TYPE;
  RANK = UNIT->RANK[KIND];
  cap_rank(UNIT, KIND, &RANK);
  OLD = RANK;
  if (OLD >= WEAPON_RANK_S) {
    return 0;
  }
  SUM = OLD + ITEM->RANK_EXP;
  if (SUM > WEAPON_RANK_S) {
    SUM = WEAPON_RANK_S;
  }
  RANK = SUM;
  cap_rank(UNIT, KIND, &RANK);
  NEW = RANK;
  if (NEW >= WEAPON_RANK_S && RanksFindS(UNIT->RANK) >= 0) {
    return 0;
  }
  UNIT->RANK[KIND] = NEW;
  OLD_LETTER = RankGetStart(OLD);
  return OLD_LETTER != RankGetStart(NEW);
}
