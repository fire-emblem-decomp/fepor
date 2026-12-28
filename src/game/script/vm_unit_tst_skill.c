#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/unit/skill_ref.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/unit/unit_lookup.h"

// script call UnitTstSkill
u8 vm_UnitTstSkill(u8 UNIT_ID, sptr SID) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);

  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  return (u8)UnitTstSkill(UNIT->SKILLS, ((SkillRef *)SkillGetBySID((const char *)SID))->id);
}
