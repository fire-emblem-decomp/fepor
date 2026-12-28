#include "m2c/m2c_prelude.h"
#include "game/screen/movie_room_work.h"

void MovieRoomHide(void *PARENT) {
  MovieRoomProc *PROC = (MovieRoomProc *)PARENT;

  PROC->W.MENU->FLAGS |= MOVIE_ROOM_HIDDEN;
}
