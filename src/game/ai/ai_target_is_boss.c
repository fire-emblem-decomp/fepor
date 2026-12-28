#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/ai_functions.h"
#include "game/proto/unit_functions.h"
#include "game/map/mind_record.h"

#ifdef __MWERKS__
s32 UnitTstSkill(void *, s32);
#else
#include "game/proto/unit_tst_skill.h"
#endif

// any enemy with the skill of a boss
s32 AiTargetIsBoss(Unit802BB9C4 *TARGET) {
  if (ForceGetRelation(TARGET->GROUP, lbl_802F99A8.UNIT->GROUP) == RELATION_HOSTILE) {
    return UnitTstSkill(TARGET->SKILLS, SID_BOSS);
  }
  return 0;
}
