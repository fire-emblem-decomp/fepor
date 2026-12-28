#include "m2c/m2c_prelude.h"
#include "game/screen/movie_room_strings.h"
#include "game/screen/movie_room_script.h"
#include "game/screen/movie_room_work.h"
#include "game/proto/proc.h"
#include "game/proto/arena.h"

// opens the movie room of the extras (E_MovieRoom)
void MovieRoomOpen(Proc802B0BB8 *PARENT) {
  MovieRoomProc *PROC = PROC_VIEW_OF(MovieRoomProc, ProcStartBlocking(MOVIE_ROOM_SCRIPT, PARENT));
  PROC->W.MENU = (MovieRoomMenu *)ArenaAlloc(sizeof(MovieRoomMenu), MOVIE_ROOM_TEXT(0xA4, ""), 0);
}
