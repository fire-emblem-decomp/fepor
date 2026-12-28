#include "m2c/m2c_prelude.h"
#include "game/event/talk_key_buffer.h"
#include "game/proto/event_functions_apart.h"
#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
char *strchr(const char *, int);
char *strcat(char *, const char *);
#endif
#include "game/event/talk_key_strings.h"

// the key of what a person says in a triangle attack: MTRI_ and the id without its PID_
char *PersonGetTriangleTalkKey(char **PERSON_ID) {
  strcpy(lbl_8031CA48, lbl_80277570.MTRI);
  strcat(lbl_8031CA48, strchr(*PERSON_ID, '_') + 1);
  return lbl_8031CA48;
}
