#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_lookup.h"

// script call UnitAddSkill
s32 vm_UnitAddSkill(u8 UNIT_ID, sptr SID) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  UnitAddSkill((u32 *)UNIT->SKILLS, (char *)SID);
  return 1;
}
