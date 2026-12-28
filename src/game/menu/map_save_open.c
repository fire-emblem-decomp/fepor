#include "m2c/m2c_prelude.h"
#include "game/proto/save_functions.h"
#include "game/map/game_state.h"

// opens the file menu from the map, the save then knows that it was made in the middle of a chapter
void MapSaveOpen(void *PARENT) {
  lbl_8033A708.SAVE_PLACE |= SAVED_ON_MAP;
  FileMenuOpenToSave(PARENT);
}
