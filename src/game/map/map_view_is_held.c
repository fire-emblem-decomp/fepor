#include "m2c/m2c_prelude.h"
#include "game/map/map_view_work.h"

s32 MapViewIsHeld(BattleVisualizeProc *PROC) {
  return PROC->W.HOLD_COUNT != 0;
}
