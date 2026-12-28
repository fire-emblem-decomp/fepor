#ifndef GAME_MOVIE_ROOM_MOVIES_H
#define GAME_MOVIE_ROOM_MOVIES_H

// a movie of the movie room: its file, the key of its name and the number of its picture
typedef struct Item802A4B60 {
  void *MOVIE;
  char *NAME;
  u8 PICTURE;
  u8 pad9[3];
} Item802A4B60;

extern Item802A4B60 MOVIE_ROOM_MOVIES[6];

#endif
