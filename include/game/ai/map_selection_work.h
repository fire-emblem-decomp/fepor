#ifndef GAME_MAP_SELECTION_WORK_H
#define GAME_MAP_SELECTION_WORK_H

#include "game/system/proc_view.h"
#include "game/map/game_state.h"

typedef struct MapSelectionWork {
  // the order whose tile is picked, and what it was before
  Selection800152E8 *SELECTION;
  u8 SAVED_ORDER;
  u8 SAVED_FACTION;
  u8 SAVED_X;
  u8 SAVED_Y;
} MapSelectionWork;

PROC_VIEW(MapSelectionProc, MapSelectionWork)
#endif
