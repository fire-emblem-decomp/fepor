#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"

// the c library's files on the programmers' machines, which a game disc has nothing for. this one is fprintf, FILE is what
// DevFileOpen gives
s32 DevFilePrint(const char *FILE, ...) {
  return 0;
}
