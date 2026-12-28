#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_tst_skill.h"

extern char lbl_80275EE0[];

// 1 when the unit's class, skills and weapon rank allow the item. silence and beast form are up to UnitStateAllowsItem
u8 UnitQualifiesForItem(Unit802BB9C4 *UNIT, ItemRec *ITEM) {
  u8 KIND;
  u8 RANK;

  if (ITEM->flags & ITEM_STAFF) goto ranks;
  if (ITEM->flags & (ITEM_FINALONLY | ITEM_BLACKONLY | ITEM_HEROONLY | ITEM_HUMANONLY | ITEM_BEASTONLY | ITEM_KNIGHTONLY | ITEM_SHOOTONLY | ITEM_EQA | ITEM_EQB | ITEM_EQC | ITEM_EQD | ITEM_EQREVA)) {
    if ((ITEM->flags & ITEM_HEROONLY) && !UnitTstSkill(UNIT->SKILLS, SID_HERO)) return 0;
    if ((ITEM->flags & ITEM_HUMANONLY) && !(UNIT->CLASS->KINDS & CLASS_IS_HUMAN)) return 0;
    if ((ITEM->flags & ITEM_BEASTONLY) && !UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE)) return 0;
    if ((ITEM->flags & ITEM_KNIGHTONLY) && !(UNIT->CLASS->KINDS & CLASS_IS_KNIGHT)) return 0;
    if ((ITEM->flags & ITEM_SHOOTONLY) && !UnitTstSkill(UNIT->SKILLS, SID_SHOOT)) return 0;
    if ((ITEM->flags & ITEM_EQA) && !UnitTstSkill(UNIT->SKILLS, SID_EQ_A)) return 0;
    if ((ITEM->flags & ITEM_EQB) && !UnitTstSkill(UNIT->SKILLS, SID_EQ_B)) return 0;
    if ((ITEM->flags & ITEM_EQC) && !UnitTstSkill(UNIT->SKILLS, SID_EQ_C)) return 0;
    if ((ITEM->flags & ITEM_EQD) && !UnitTstSkill(UNIT->SKILLS, SID_EQ_D)) return 0;
    if ((ITEM->flags & ITEM_EQREVA) && UnitTstSkill(UNIT->SKILLS, SID_EQREV_A)) return 0;
    if ((ITEM->flags & ITEM_FINALONLY) && !UnitTstSkill(UNIT->SKILLS, SID_FINAL)) return 0;
    if (ITEM->flags & ITEM_BLACKONLY) {
      Unit802BB9C4Class *CLASS = UNIT->CLASS;
      if (CLASS != JobGetByJID(lbl_80275EE0 + 0x39)) return 0;
    }
  }
  switch (ITEM->TYPE) {
  case ITEM_KIND_KNIFE:
    return UnitTstSkill(UNIT->SKILLS, SID_EQUIPKNIFE);
  case ITEM_KIND_FANG:
    return UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE);
  case ITEM_KIND_ROD:
    if (!UnitTstSkill(UNIT->SKILLS, SID_EQUIPLIGHT)) return 0;
    break;
  case ITEM_KIND_ACC:
    return 1;
  case ITEM_KIND_ITEM:
    return 0;
  }
ranks:
  KIND = ITEM->TYPE;
  RANK = UNIT->RANK[KIND];
  if (KIND == ITEM_KIND_ROD && UnitTstSkill(UNIT->SKILLS, SID_EQRD)) goto cap;
  if (UNIT->CLASS->RANK[KIND] == 0) {
    switch (KIND) {
    case ITEM_KIND_SWORD:
      if (!UnitTstSkill(UNIT->SKILLS, SID_EQSW)) { RANK = 0; goto done; }
      break;
    case ITEM_KIND_LANCE:
      if (!UnitTstSkill(UNIT->SKILLS, SID_EQLA)) { RANK = 0; goto done; }
      break;
    case ITEM_KIND_AXE:
      if (!UnitTstSkill(UNIT->SKILLS, SID_EQAX)) { RANK = 0; goto done; }
      break;
    case ITEM_KIND_BOW:
      if (!UnitTstSkill(UNIT->SKILLS, SID_EQBW)) { RANK = 0; goto done; }
      break;
    case ITEM_KIND_ROD:
      if (!UnitTstSkill(UNIT->SKILLS, SID_EQRD)) { RANK = 0; goto done; }
      break;
    }
  }
  if (UnitTstSkill(UNIT->SKILLS, SID_HIGHER)) {
    if (RANK > WEAPON_RANK_S) RANK = WEAPON_RANK_S;
    goto done;
  }
cap:
  if (RANK > WEAPON_RANK_B) RANK = WEAPON_RANK_B;
done:
  return RANK >= (u8) (ITEM->RANK + (u8) (ITEM->RANK == 0));
}
