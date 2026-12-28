#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/map/game_state.h"

// the day of the chapter that the biorhythms go by, a week for each
s32 RhythmDay(void *CLOCK) {
  return lbl_8033A708.CHAPTER * 7 + 0x39A81;
}
