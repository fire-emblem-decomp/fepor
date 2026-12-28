#include "m2c/m2c_prelude.h"
#include "game/proto/steal_target_filters.h"
#include "game/ai/ai_row.h"
#include "game/ai/ai_row_record.h"
#include "game/ai/ai_state.h"
#ifndef __MWERKS__
#include "game/proto/ai_count_targets_near.h"
#endif
#pragma force_active off

/* tu file AiRowCountTargets */
#pragma push
#ifdef __MWERKS__
void *AiCountTargetsNear(f32, StealTargetPredicate, void *, s32);

#endif

#pragma force_active on
// row 500: counts the targets within x8 times the movement of the unit (in 1/65536), with the range of its weapon on top
// when xC is set, and writes the number as result x4
void AiRowCountTargets(Unit802BB9C4 *UNIT) {
#ifdef __MWERKS__
  AiEnt80375BA0 *ROW = lbl_80375BA0;
  lbl_803353C0.handler[PORT_RD32(s32, ROW->x4)] = AiCountTargetsNear((f32)PORT_RD32(s32, ROW->x8) / (65536.0f), row_targets(ROW), UNIT, !!PORT_RD32(s32, ROW->xC));
#else
  const AiEnt80375BA0 *ROW = lbl_80375BA0;
  const s32 STATE_INDEX = PORT_RD32(s32, ROW->x4);
  const f32 SCALE = (f32)PORT_RD32(s32, ROW->x8) / 65536.0f;
  const u8 WEAPON_RANGE = PORT_RD32(s32, ROW->xC) != 0;
  lbl_803353C0.state[STATE_INDEX] = AiCountTargetsNear(row_targets(ROW), UNIT, WEAPON_RANGE, SCALE);
#endif
  next_row(UNIT);
}
#pragma pop
