#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/map/visitor_obj.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_functions.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"

#pragma opt_common_subs off
static inline u8 has_skill(Unit802BB9C4 *UNIT, s32 SKILL) {
  return UnitTstSkill(UNIT->SKILLS, SKILL);
}

// lists an enemy that is neither a boss nor a final one
void RoarVisitUnit(VisitorObj *COLLECTOR, Unit802BB9C4 *TARGET) {
  if (ForceGetRelation(((Unit802BB9C4 *)COLLECTOR->unit)->GROUP, TARGET->GROUP) == RELATION_HOSTILE &&
      has_skill(TARGET, SID_BOSS) == 0 && has_skill(TARGET, SID_FINAL) == 0) {
    KouhoListAdd(&lbl_802F99C0, TARGET->UX, TARGET->UY, TARGET->ID, 0);
  }
}
