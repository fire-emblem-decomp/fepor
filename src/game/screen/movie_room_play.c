#include "m2c/m2c_prelude.h"
#include "game/screen/movie_room_movies.h"
#include "game/screen/movie_room_work.h"
#include "game/proto/movie.h"

// plays the movie the cursor is on
void MovieRoomPlay(void *PARENT) {
  MovieRoomProc *PROC = (MovieRoomProc *)PARENT;
  MoviePlay(MOVIE_ROOM_MOVIES[PROC->W.MENU->SELECTED].MOVIE, 0, 1);
}
