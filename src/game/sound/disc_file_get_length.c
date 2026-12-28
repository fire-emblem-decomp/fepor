#include "m2c/m2c_prelude.h"
#include "game/proto/sound_functions.h"

s32 DiscFileGetLength(void *FILE) {
  return ((File *)FILE)->fi.length;
}
