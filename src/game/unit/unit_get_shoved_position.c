#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"
// where a shoved unit ends up: DISTANCE tiles on from its place, away from the unit that shoves
void UnitGetShovedPosition(Unit802BB9C4 *UNIT, Unit802BB9C4 *TARGET, s32 DISTANCE, s8 *OUT_X, s8 *OUT_Y) {
  s8 DX = TARGET->X - UNIT->X;
  s8 DY = TARGET->UY - UNIT->UY;
  s32 SHIFT_X = DX * DISTANCE;
  s32 SHIFT_Y;
  *OUT_X = SHIFT_X + TARGET->X;
  SHIFT_Y = DY * DISTANCE;
  *OUT_Y = SHIFT_Y + TARGET->UY;
}
