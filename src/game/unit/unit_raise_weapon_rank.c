// UnitGetWeaponRank and UnitLimitWeaponRank inlined: read plus cap, then cap of the next growth step
// u8 return on RankGetNext avoids narrowing its result at the bind
#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/item_functions.h"
#pragma force_active off
#pragma use_lmw_stmw on

static inline void read_rank(Unit802BB9C4 *UNIT, s32 KIND_ARG, u8 *RANK) {
  u8 KIND = KIND_ARG;
  *RANK = UNIT->RANK[KIND];
  if (KIND != ITEM_KIND_ROD || !UnitTstSkill(UNIT->SKILLS, SID_EQRD)) {
    if (UNIT->CLASS->RANK[KIND] == 0) {
      switch ((u8)KIND_ARG) {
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

static inline void cap_rank(Unit802BB9C4 *UNIT, s32 KIND_ARG, u8 KIND, u8 *RANK) {
  if ((u8)KIND_ARG != ITEM_KIND_ROD || !UnitTstSkill(UNIT->SKILLS, SID_EQRD)) {
    if (UNIT->CLASS->RANK[KIND] == 0) {
      switch ((u8)KIND_ARG) {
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

// raises a weapon rank to the next letter. returns 1 when the letter changed
s32 UnitRaiseWeaponRank(u8 *RECORD, s32 KIND_ARG) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)RECORD;
  u8 NEW;
  u8 OLD;
  u8 OLD_LETTER;
  u8 NEW_LETTER;
  u8 KIND = KIND_ARG;

  read_rank(UNIT, KIND_ARG, &OLD);
  NEW = RankGetNext(OLD);
  cap_rank(UNIT, KIND_ARG, KIND, &NEW);
  UNIT->RANK[KIND] = NEW;
  OLD_LETTER = RankGetStart(OLD);
  NEW_LETTER = RankGetStart(NEW);
  return OLD_LETTER != NEW_LETTER;
}
