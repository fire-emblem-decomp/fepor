#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/text/message_variables.h"

#ifdef PORT_GAME_SDK
u32 strlen(const char *);
char *strcpy(char *, const char *);
#endif

// sets what stands for @{NUMBER} in the next messages
void MessageSetVariable(s32 NUMBER, char *TEXT) {
  Var802B91F0 *VARIABLE = &lbl_802B91F0[NUMBER];
  VARIABLE->LENGTH = strlen(TEXT);
  strcpy(VARIABLE->TEXT, TEXT);
}
