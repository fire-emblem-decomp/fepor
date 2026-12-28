#ifndef GAME_GMAP_WORK_H
#define GAME_GMAP_WORK_H

#include "game/system/proc_view.h"

// the process of an open world map, world_map.c

typedef struct GMapDispWork {
  // which of GMAP_SLOTS
  u8 INDEX;
} GMapDispWork;

PROC_VIEW(GMapDispProc, GMapDispWork)
#endif
