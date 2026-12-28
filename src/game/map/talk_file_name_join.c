#include "m2c/m2c_prelude.h"
#include "game/map/joined_path.h"
#include "game/proto/map_functions.h"
#ifdef PORT_GAME_SDK
char *strcpy(char *d, const char *s);
char *strcat(char *d, const char *s);
#endif

// joins a folder, a name and a suffix that may be NULL. the text is valid until the next call
char *TalkFileNameJoin(const char *FOLDER, const char *NAME, const char *SUFFIX) {
  strcpy(lbl_802FA300, FOLDER);
  strcat(lbl_802FA300, NAME);
  if (SUFFIX != NULL) {
    strcat(lbl_802FA300, SUFFIX);
  }
  return lbl_802FA300;
}
