#include "m2c/m2c_prelude.h"
#include "game/event/talk_key_buffer.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"
#include "game/event/talk_key_strings.h"
#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
#endif

// the id of the large portrait of a person: FID_L_ in place of FID_
char *PersonGetLargePortrait(Unit802BB9C4Person *PERSON) {
  strcpy(lbl_8031CA48, lbl_80277570.FID_L);
  strcat(lbl_8031CA48, PORT_PTR(char, PERSON->PORTRAIT) + 4);
  return lbl_8031CA48;
}
