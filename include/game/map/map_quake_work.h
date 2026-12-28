#ifndef GAME_MAP_QUAKE_WORK_H
#define GAME_MAP_QUAKE_WORK_H

#include "game/system/proc_view.h"
#include "game/map/map_camera_record.h"

// a quake that shakes the map camera
typedef struct MapQuakeWork {
  s32 FRAME;
  // how far it swings, 0 to 100
  s32 AMPLITUDE;
  // the ticks of a swing, and the swings that are left. 0 or less goes on
  s32 PERIOD;
  s32 REPEATS;
  s32 TARGET_AMPLITUDE;
  V8028E0F4 *CAMERA;
} MapQuakeWork;

PROC_VIEW(MapQuakeProc, MapQuakeWork)

#endif
