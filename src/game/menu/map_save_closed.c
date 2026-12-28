#include "m2c/m2c_prelude.h"
#include "game/map/game_state.h"

// the file menu is closed again
void MapSaveClosed(void) {
  lbl_8033A708.SAVE_PLACE &= ~SAVED_ON_MAP;
}
