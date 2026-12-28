#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"

// adds build and movement gains, each gain is at most 99 and 20
void UnitAddBuildAndMove(void *RECORD, s32 BUILD, s32 MOVE) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)RECORD;
  UNIT->UBUILD_GAIN = (u8)(UNIT->UBUILD_GAIN + BUILD);
  UNIT->UMOVE_GAIN = (u8)(UNIT->UMOVE_GAIN + MOVE);
  if (UNIT->BUILD_GAIN > BUILD_CAP) {
    UNIT->UBUILD_GAIN = BUILD_CAP;
  }
  if (UNIT->MOVE_GAIN > MOVE_CAP) {
    UNIT->UMOVE_GAIN = MOVE_CAP;
  }
}
