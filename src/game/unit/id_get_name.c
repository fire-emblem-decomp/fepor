#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"

#ifdef PORT_GAME_SDK
char *strchr(const char *, int);
#endif

// an id without what stands before its first "_"
char *IdGetName(char **ID) {
  return strchr(*ID, '_') + 1;
}
