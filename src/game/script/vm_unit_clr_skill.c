#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_functions.h"
#include "game/unit/skill_ref.h"
#include "game/unit/unit_lookup.h"
#include "game/proto/system_functions.h"

// script call UnitClrSkill
s32 vm_UnitClrSkill(u8 UNIT_ID, sptr SID) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);

  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  UnitClrSkill((u32 *)UNIT->SKILLS, ((SkillRef *)SkillGetBySID((const char *)SID))->id);
  return 1;
}
