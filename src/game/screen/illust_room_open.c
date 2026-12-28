#include "m2c/m2c_prelude.h"
#include "game/screen/illust_room_strings.h"
#include "game/screen/illust_room_script.h"
#include "game/screen/illust_room_work.h"
#include "game/proto/proc.h"
#include "game/proto/arena.h"

// opens the illustration room of the extras (E_IllustRoom)
void IllustRoomOpen(void *PARENT) {
  IllustRoomProc *PROC = PROC_VIEW_OF(IllustRoomProc, ProcStartBlocking(ILLUST_ROOM_SCRIPT, PARENT));
  PROC->W.GRID = (IllustGrid *)ArenaAlloc(sizeof(IllustGrid), ILLUST_ROOM_TEXT(0x3B, ""), 0);
}
