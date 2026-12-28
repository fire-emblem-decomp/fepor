#include "m2c/m2c_prelude.h"
#include "game/system/cache_flags.h"
#include "game/screen/movie_room_strings.h"
#include "game/proto/text_functions_apart.h"
#include "game/proto/proc.h"
#include "game/proto/file_cache.h"

// waits for the pictures
void MovieRoomLoad(void *PROC) {
  char PATH[0x40];

  LanguagePath(PATH, MOVIE_ROOM_TEXT(0xE1, "window/"), MOVIE_ROOM_TEXT(0xE9, "movieroom.tpl"));
  if (CacheGetFlags(PATH) & CACHE_READY) {
    ProcWake(PROC);
  }
}
