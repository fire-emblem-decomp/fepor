#include "m2c/m2c_prelude.h"
#include "game/map/map_view_script.h"
#include "game/map/map_view_work.h"
#include "game/proto/proc.h"
#include "game/proto/map_functions.h"

void MapViewRelease(void *ARG0) {
  BattleVisualizeProc *PROC = PROC_VIEW_OF(BattleVisualizeProc, ProcFind(MAP_VIEW_SCRIPT));
  if (PROC != NULL) {
    PROC->W.HOLD_COUNT -= 1;
  }
}
