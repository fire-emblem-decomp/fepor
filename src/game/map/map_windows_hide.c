#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/ctrl_info_hide.h"
#include "game/proto/terrain_info.h"
#include "game/proto/unit_info.h"

// the windows around the map: the terrain and the turn, the balloon of the unit under the cursor and the button hints
void MapWindowsHide(void) {
    TerrainInfoHide();
    UnitInfoHide();
    CtrlInfoHide();
}
