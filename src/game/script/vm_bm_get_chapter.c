#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/map/game_state.h"

// script call BMGetChapter
u8 vm_BMGetChapter(void) {
  return lbl_8033A708.CHAPTER;
}
