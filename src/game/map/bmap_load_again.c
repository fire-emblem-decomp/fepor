#include "m2c/m2c_prelude.h"
#include "game/proto/bm_state.h"
#include "game/proto/unit_functions_apart.h"

#include "game/map/game_state.h"

// loads the map again after a battle scene, as its events had left it
void BMapLoadAgain(void) {
  BMLoadMap(&lbl_8033A708, lbl_8033A708.NAME);
  BMRestoreMapEvents(&lbl_8033A708);
  UnitsLoadModelsOnMap();
  UnitsUpdatePlaces();
}
