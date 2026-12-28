#include "m2c/m2c_prelude.h"
#include "game/map/map_view_script.h"
#include "game/map/map_view_work.h"
#include "game/proto/proc.h"
#include "game/proto/map_functions.h"

// a screen or a movie covers the map, which isn't drawn until MapViewRelease was called as often. ARG0 isn't used
PORT_C_ENTRY void MapViewHold(sptr ARG0) {
  BattleVisualizeProc *PROC = PROC_VIEW_OF(BattleVisualizeProc, ProcFind(MAP_VIEW_SCRIPT));
  if (PROC != NULL) {
    PROC->W.HOLD_COUNT += 1;
  }
}
