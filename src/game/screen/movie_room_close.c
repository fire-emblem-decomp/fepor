#include "m2c/m2c_prelude.h"
#include "game/screen/movie_room_work.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/file_cache.h"
#include "game/proto/arena.h"

void MovieRoomClose(void *PARENT) {
  MovieRoomProc *PROC = (MovieRoomProc *)PARENT;
  MovieRoomMenu *MENU = PROC->W.MENU;

  TexturesReleaseSlot(&MENU->PICTURES);
  ArenaFree((u8 *)MENU);
}
