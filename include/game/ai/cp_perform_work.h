#ifndef GAME_CP_PERFORM_WORK_H
#define GAME_CP_PERFORM_WORK_H

#include "game/system/proc_view.h"

typedef struct MapAction80298838Work {
  u8 (*CHECK)(void);
  // the player sees the move, it isn't hidden by the fog
  u8 SHOWN;
} MapAction80298838Work;

PROC_VIEW(MapAction80298838Proc, MapAction80298838Work)
PORT_LAYOUT(MapAction80298838WorkLayout,
  PORT_OFFSET(MapAction80298838Proc, W.CHECK) == 0x30 &&
  PORT_OFFSET(MapAction80298838Proc, W.SHOWN) == 0x34)

#endif
