#include "m2c/m2c_prelude.h"
#include "game/event/talk_key_buffer.h"
#include "game/proto/event_functions.h"
#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
char *strchr(const char *, int);
char *strcat(char *, const char *);
#endif
#include "game/event/talk_key_strings.h"

// the key of what a person says when it escapes from the map, MESC_ and the id
char *PersonGetEscapeTalkKey(char **PERSON_ID) {
  strcpy(lbl_8031CA48, lbl_80277570.MESC);
  strcat(lbl_8031CA48, strchr(*PERSON_ID, '_') + 1);
  return lbl_8031CA48;
}
