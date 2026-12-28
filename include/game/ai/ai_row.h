// what the rows of a behaviour share (AiEnt80375BA0)
#ifndef GAME_AI_ROW_H
#define GAME_AI_ROW_H
#include "game/ai/ai_behaviour_kind.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_row_record.h"
#include "game/ai/ai_state.h"
#include "game/proto/steal_target_filters.h"

// moves the behaviour that is running on to its next row
static inline void next_row(Unit802BB9C4 *UNIT) {
  if (lbl_80375B9C == 0) {
    UNIT->ATTACK_STEP++;
  } else {
    UNIT->MOVE_STEP++;
  }
}

// the filter for the targets of a row: any enemy, the people it names, or the enemies it doesn't name
static inline StealTargetPredicate row_targets(const AiEnt80375BA0 *ROW) {
  return PORT_RD32(u32, ROW->x14.val) == 0 ? AiTargetIsEnemy : (PORT_RD32(s32, ROW->x10) != 0 ? AiTargetIsUnlisted : AiTargetIsListed);
}

#endif
