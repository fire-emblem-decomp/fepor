#include "m2c/m2c_prelude.h"
#include "game/proto/bm_state.h"
#include "game/proto/unit_functions.h"
#include "game/map/game_state.h"

// takes the map and the models out of memory to make room for the battle scene
void BMapFree(sptr PROC) {
  BMFreeMap((void *)&lbl_8033A708, (void *)PROC);
  UnitsFreeModels();
}
