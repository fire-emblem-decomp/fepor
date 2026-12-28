#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"
#include "game/map/mind_record.h"
#include "game/proto/steal_target_filters.h"

// a unit of the same army
s32 AiTargetIsSameArmy(Unit802BB9C4 *TARGET) {
  return ForceGetRelation(TARGET->GROUP, lbl_802F99A8.UNIT->GROUP) == RELATION_SAME;
}
