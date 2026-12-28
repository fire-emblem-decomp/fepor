#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_get_build.h"
#include "game/proto/unit_get_def.h"
#include "game/proto/unit_get_gauge.h"
#include "game/proto/unit_get_luck.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_get_mdef.h"
#include "game/proto/unit_get_mpow.h"
#include "game/proto/unit_get_quick.h"
#include "game/proto/unit_get_str.h"
#include "game/proto/unit_get_tech.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_stats.h"
#include "game/proto/vm_unit_values.h"
#include "game/unit/unit_lookup.h"

// what a script reads with UnitGet, and the few of them that it writes with UnitSet
typedef enum UnitField {
  UNIT_FIELD_NONE,
  UNIT_FIELD_NEXT,
  UNIT_FIELD_PREV,
  UNIT_FIELD_FACTION,
  // the unit it carries or that carries it
  UNIT_FIELD_LINK,
  UNIT_FIELD_ID,
  UNIT_FIELD_LEVEL,
  UNIT_FIELD_EXP,
  UNIT_FIELD_GAUGE,
  UNIT_FIELD_X,
  UNIT_FIELD_Y,
  UNIT_FIELD_RHYTHM,
  UNIT_FIELD_MAX_HP,
  UNIT_FIELD_HP,
  UNIT_FIELD_STRENGTH,
  UNIT_FIELD_MAGIC,
  UNIT_FIELD_SKILL,
  UNIT_FIELD_SPEED,
  UNIT_FIELD_LUCK,
  UNIT_FIELD_DEFENSE,
  UNIT_FIELD_RESISTANCE,
  UNIT_FIELD_BUILD,
  UNIT_FIELD_MOVE,
  UNIT_FIELD_SIGHT,
  // the step of its biorhythm
  UNIT_FIELD_RHYTHM_PHASE,
  UNIT_FIELD_KILLS,
  UNIT_FIELD_TILES_WALKED = 27,
  UNIT_FIELD_COUNT_H230,
  UNIT_FIELD_COUNT_H232 = 32,
  UNIT_FIELD_LAST_CHAPTER,
  UNIT_FIELD_COUNT_B235,
  UNIT_FIELD_ORDER_STEP,
  UNIT_FIELD_PERSON,
  UNIT_FIELD_CLASS,
  UNIT_FIELD_AFFILIATION,
  UNIT_FIELD_RANK_SWORD,
  UNIT_FIELD_RANK_LANCE,
  UNIT_FIELD_RANK_AXE,
  UNIT_FIELD_RANK_BOW,
  UNIT_FIELD_RANK_FLAME,
  UNIT_FIELD_RANK_THUNDER,
  UNIT_FIELD_RANK_WIND,
  UNIT_FIELD_RANK_ROD,
  // the staff rank again, for a unit whose skill lets it use staves
  UNIT_FIELD_RANK_ROD_BY_SKILL,
  UNIT_FIELD_USES_KNIVES
} UnitField;

// script call UnitSet
s32 vm_UnitSet(u8 UNIT_ID, u32 FIELD, s32 VALUE) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);

  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  switch (FIELD) {
  case UNIT_FIELD_NONE:
    return 0;
  case UNIT_FIELD_LEVEL:
    UNIT->LEVEL = VALUE;
    break;
  case UNIT_FIELD_EXP:
    UnitSetEXP(UNIT, VALUE);
    break;
  case UNIT_FIELD_GAUGE:
    UNIT->GAUGE = VALUE;
    break;
  case UNIT_FIELD_HP:
    UnitSetHP(UNIT, VALUE);
    break;
  case UNIT_FIELD_RHYTHM_PHASE:
    UNIT->F228.RHYTHM = VALUE;
    break;
  case UNIT_FIELD_AFFILIATION:
    UnitSetAffiliation(UNIT, VALUE);
    break;
  }
  return VALUE;
}

extern const f32 lbl_80378098;

// script call UnitGet
s32 vm_UnitGet(u8 UNIT_ID, u32 FIELD) {
  Unit802BB9C4 *UNIT;

  UNIT = unit_by_id(UNIT_ID);
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  switch (FIELD) {
  case UNIT_FIELD_NONE:
    return 0;
  case UNIT_FIELD_NEXT:
    if (UNIT->NEXT != NULL) {
      return UNIT->NEXT->ID;
    }
    return 0;
  case UNIT_FIELD_PREV:
    if (UNIT->PREV != NULL) {
      return UNIT->PREV->ID;
    }
    return 0;
  case UNIT_FIELD_FACTION:
    return UNIT->GROUP->FACTION;
  case UNIT_FIELD_LINK:
    if (UNIT->LINK != NULL) {
      return UNIT->LINK->ID;
    }
    return 0;
  case UNIT_FIELD_ID:
    return UNIT->ID;
  case UNIT_FIELD_LEVEL:
    return UNIT->SLEVEL;
  case UNIT_FIELD_EXP:
    return UnitGetExp(UNIT);
  case UNIT_FIELD_GAUGE:
    // 100 more for a laguz
    return (s8)UnitGetGauge(UNIT) + ((u8)UnitTstSkill((u32 *)UNIT->SKILLS, SID_LYCANTHROPE) ? 100 : 0);
  case UNIT_FIELD_X:
    return UNIT->X;
  case UNIT_FIELD_Y:
    return UNIT->Y;
  case UNIT_FIELD_RHYTHM:
    return lbl_80378098 * UnitGetRhythm(UNIT, -1);
  case UNIT_FIELD_MAX_HP:
    return UnitGetMaxHP(UNIT);
  case UNIT_FIELD_HP:
    return UNIT->HP;
  case UNIT_FIELD_STRENGTH:
    return UnitGetStr(UNIT);
  case UNIT_FIELD_MAGIC:
    return UnitGetMpow(UNIT);
  case UNIT_FIELD_SKILL:
    return UnitGetTech(UNIT);
  case UNIT_FIELD_SPEED:
    return UnitGetQuick(UNIT);
  case UNIT_FIELD_LUCK:
    return UnitGetLuck(UNIT);
  case UNIT_FIELD_DEFENSE:
    return UnitGetDef(UNIT);
  case UNIT_FIELD_RESISTANCE:
    return UnitGetMdef(UNIT);
  case UNIT_FIELD_BUILD:
    return UnitGetBuild(UNIT);
  case UNIT_FIELD_MOVE:
    return UnitGetMove(UNIT);
  case UNIT_FIELD_SIGHT:
    return UnitGetSight(UNIT);
  case UNIT_FIELD_RHYTHM_PHASE:
    return UNIT->F228.URHYTHM;
  case UNIT_FIELD_KILLS:
    return UNIT->F228.KILLS;
  case UNIT_FIELD_TILES_WALKED:
    return UNIT->F228.TILES_WALKED;
  case UNIT_FIELD_COUNT_H230:
    return UNIT->F228.H230;
  case UNIT_FIELD_COUNT_H232:
    return UNIT->F228.H232;
  case UNIT_FIELD_LAST_CHAPTER:
    return UNIT->F228.LAST_CHAPTER;
  case UNIT_FIELD_COUNT_B235:
    return UNIT->F228.B235;
  case UNIT_FIELD_ORDER_STEP:
    return ArmyGetOrderStep(UNIT->ORDER_ARMY);
  case UNIT_FIELD_PERSON:
    return UNIT->PERSON->INDEX;
  case UNIT_FIELD_CLASS:
    return UNIT->CLASS->INDEX;
  case UNIT_FIELD_AFFILIATION:
    return UNIT->AFFILIATION;
  case UNIT_FIELD_RANK_SWORD:
    return UnitGetWeaponRank(UNIT, ITEM_KIND_SWORD);
  case UNIT_FIELD_RANK_LANCE:
    return UnitGetWeaponRank(UNIT, ITEM_KIND_LANCE);
  case UNIT_FIELD_RANK_AXE:
    return UnitGetWeaponRank(UNIT, ITEM_KIND_AXE);
  case UNIT_FIELD_RANK_BOW:
    return UnitGetWeaponRank(UNIT, ITEM_KIND_BOW);
  case UNIT_FIELD_RANK_FLAME:
    return UnitGetWeaponRank(UNIT, ITEM_KIND_FLAME);
  case UNIT_FIELD_RANK_THUNDER:
    return UnitGetWeaponRank(UNIT, ITEM_KIND_THUNDER);
  case UNIT_FIELD_RANK_WIND:
    return UnitGetWeaponRank(UNIT, ITEM_KIND_WIND);
  case UNIT_FIELD_RANK_ROD:
    return UnitGetWeaponRank(UNIT, ITEM_KIND_ROD);
  case UNIT_FIELD_RANK_ROD_BY_SKILL:
    if ((u8)UnitTstSkill((u32 *)UNIT->SKILLS, SID_EQRD)) {
      return UnitGetWeaponRank(UNIT, ITEM_KIND_ROD);
    }
    return 0;
  case UNIT_FIELD_USES_KNIVES:
    return (u8)UnitTstSkill((u32 *)UNIT->SKILLS, SID_EQUIPKNIFE) != 0;
  }
  return 0;
}
