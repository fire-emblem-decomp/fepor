#include "m2c/m2c_prelude.h"
#include "game/strraw.h"
#include "game/proto/system_functions.h"

// a character of a string
char *StrGetChar(void *TEXT, s32 INDEX) {
  return ((StrRaw *)TEXT)->data + INDEX;
}
