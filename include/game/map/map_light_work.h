#ifndef GAME_MAP_LIGHT_WORK_H
#define GAME_MAP_LIGHT_WORK_H

#include "game/system/proc_view.h"

// makes the light of the map brighter or darker. CURRENT, FROM and TO are in percent
typedef struct MapLightWork {
  s32 CURRENT;
  s32 FROM;
  s32 TO;
  s32 ELAPSED;
  s32 DURATION;
  s32 COUNT;
  void *ITEMS[10];
} MapLightWork;

PROC_VIEW(MapLightProc, MapLightWork)

#endif
