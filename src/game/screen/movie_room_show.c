#include "m2c/m2c_prelude.h"
#include "game/screen/movie_room_work.h"

// the movie is over
void MovieRoomShow(void *PARENT) {
  MovieRoomProc *PROC = (MovieRoomProc *)PARENT;

  PROC->W.MENU->FLAGS &= ~MOVIE_ROOM_HIDDEN;
}
