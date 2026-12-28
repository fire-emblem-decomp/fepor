#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/unit/skill_ids.h"
#include "game/proto/unit_tst_skill.h"

// a laguz stone is for a laguz that isn't in beast form
s32 LaguzStoneIsUseful(u8 *USER, uptr ITEM) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)USER;
  if (UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE) == 0) {
    return 0;
  }
  return UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE) == 0;
}
