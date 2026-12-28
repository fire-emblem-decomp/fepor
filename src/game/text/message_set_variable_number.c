#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/text/message_variables.h"

void itoa(s32, char *, s32);
#ifdef PORT_GAME_SDK
u32 strlen(const char *);
#endif

// the same with a number
char *MessageSetVariableNumber(s32 NUMBER, s32 VALUE) {
  Var802B91F0 *VARIABLE = &lbl_802B91F0[NUMBER];
  itoa(VALUE, VARIABLE->TEXT, 10);
  VARIABLE->LENGTH = strlen(VARIABLE->TEXT);
  return VARIABLE->TEXT;
}
