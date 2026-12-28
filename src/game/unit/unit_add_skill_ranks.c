#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"

// gives a unit rank e in the weapons its skills add to the class
void UnitAddSkillRanks(Unit802BB9C4 *UNIT) {
  if (UNIT->RANK[ITEM_KIND_SWORD] == 0 && UnitTstSkill(UNIT->SKILLS, SID_EQSW) != 0) {
    UNIT->RANK[ITEM_KIND_SWORD] = 1;
  }
  if (UNIT->RANK[ITEM_KIND_LANCE] == 0 && UnitTstSkill(UNIT->SKILLS, SID_EQLA) != 0) {
    UNIT->RANK[ITEM_KIND_LANCE] = 1;
  }
  if (UNIT->RANK[ITEM_KIND_AXE] == 0 && UnitTstSkill(UNIT->SKILLS, SID_EQAX) != 0) {
    UNIT->RANK[ITEM_KIND_AXE] = 1;
  }
  if (UNIT->RANK[ITEM_KIND_BOW] == 0 && UnitTstSkill(UNIT->SKILLS, SID_EQBW) != 0) {
    UNIT->RANK[ITEM_KIND_BOW] = 1;
  }
  if (UNIT->RANK[ITEM_KIND_ROD] == 0 && UnitTstSkill(UNIT->SKILLS, SID_EQRD) != 0) {
    UNIT->RANK[ITEM_KIND_ROD] = 1;
  }
}
