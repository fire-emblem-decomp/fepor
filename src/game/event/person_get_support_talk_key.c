#include "m2c/m2c_prelude.h"
#include "game/event/talk_key_buffer.h"
#include "game/proto/event_functions_apart.h"
#ifdef PORT_GAME_SDK
char *strcat(char *, const char *);
char *strchr(const char *, s32);
char *strcpy(char *, const char *);
#endif
#include "game/event/talk_key_strings.h"

// the first four letters of a name, which decide the order
#define NAME_ORDER(NAME) ((u32)((*(NAME) << 24) + (*((NAME) + 1) << 16) + (*((NAME) + 2) << 8) + *((NAME) + 3)))

// the key of the support conversation of two persons at a rank, MYELL_IKE_SOREN_B: the names in alphabetical order, then the rank
char *PersonGetSupportTalkKey(char **FIRST_ID, char **SECOND_ID, u8 RANK) {
  char *FIRST;
  char *SECOND;

  strcpy(lbl_8031CA48, lbl_80277570.MYELL);
  FIRST = strchr(*FIRST_ID, '_') + 1;
  SECOND = strchr(*SECOND_ID, '_') + 1;
  // rule: bytes compare the four-character keys after the prefix
  if (NAME_ORDER(FIRST) < NAME_ORDER(SECOND)) {
    strcat(lbl_8031CA48, FIRST);
    strcat(lbl_8031CA48, lbl_80277570.SEP);
    strcat(lbl_8031CA48, SECOND);
  } else {
    strcat(lbl_8031CA48, SECOND);
    strcat(lbl_8031CA48, lbl_80277570.SEP);
    strcat(lbl_8031CA48, FIRST);
  }
  switch (RANK) {
  case 1:
    strcat(lbl_8031CA48, lbl_80277570.SEP_C);
    break;
  case 2:
    strcat(lbl_8031CA48, lbl_80277570.SEP_B);
    break;
  case 3:
    strcat(lbl_8031CA48, lbl_80277570.SEP_A);
    break;
  }
  return lbl_8031CA48;
}
