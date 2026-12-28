#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/game_ticks.h"

// how long the last tick took
s64 GameGetTickLength(void) {
  return lbl_803753C8 - lbl_803753C0;
}
