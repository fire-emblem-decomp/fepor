#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_functions.h"
#include "game/proto/army.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_record.h"
#pragma use_lmw_stmw on

static inline Unit802BB9C4 *unit_by_id(u8 i) {
  if (i != 0) {
    return &lbl_802BB9C4[i - 1];
  }
  return NULL;
}

// what the units around change for one unit: 5 less hit and critical for each enemy with daunt within 3 tiles, 5 more hit
// and avoid when the leader of its army has charm and stands that near. the player's units have no leader for this
void UnitGetNearbyBonus(Unit802BB9C4 *UNIT, s32 *HIT, s32 *AVOID, s32 *CRITICAL) {
  u8 FACTIONS[16];
  s32 i;
  Unit802BB9C4 *OTHER;
  u8 DISTANCE;

  *HIT = 0;
  *AVOID = 0;
  *CRITICAL = 0;
  FactionMaskForQuery(3, FACTIONS);
  for (i = 1; i <= 0x9F; i++) {
    OTHER = unit_by_id(i);
    if (OTHER->PERSON != NULL && FACTIONS[OTHER->GROUP->FACTION] != 0) {
      DISTANCE = UnitGetDistance(UNIT, OTHER);
      if (DISTANCE <= 3 && DISTANCE >= 1 && UnitTstSkill(OTHER->SKILLS, SID_HORROR) && ForceGetRelation(UNIT->GROUP, OTHER->GROUP) == RELATION_HOSTILE) {
        *HIT -= 5;
        *CRITICAL -= 5;
      }
    }
  }
  switch (UNIT->GROUP->FACTION) {
  case 0:
  case 5:
  case 6:
    break;
  default:
    OTHER = UnitGetLeader(UNIT);
    if (OTHER != NULL && UnitTstSkill(OTHER->SKILLS, SID_CHARISMA)) {
      DISTANCE = UnitGetDistance(UNIT, OTHER);
      if (DISTANCE >= 1 && DISTANCE <= 3) {
        *HIT += 5;
        *AVOID += 5;
      }
    }
    break;
  }
}
