#ifndef GAME_ILLUST_ROOM_WORK_H
#define GAME_ILLUST_ROOM_WORK_H

#include "game/system/proc_view.h"

#include "game/screen/illust_room_grid.h"

typedef struct IllustRoomWork {
  IllustGrid *GRID;
} IllustRoomWork;

PROC_VIEW(IllustRoomProc, IllustRoomWork)
#endif
