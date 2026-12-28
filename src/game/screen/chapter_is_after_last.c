#include "m2c/m2c_prelude.h"
#include "game/map/game_state.h"

// the chapter after the last one, where the end of the game plays
s32 ChapterIsAfterLast(void) {
  return lbl_8033A708.CHAPTER == 32;
}
