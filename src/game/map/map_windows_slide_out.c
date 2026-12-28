#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/terrain_info.h"
#include "game/proto/unit_info.h"

void CtrlInfoSlideOutLater(void);

void MapWindowsSlideOut(void) {
    TerrainInfoSlideOut();
    UnitInfoFadeOut();
    CtrlInfoSlideOutLater();
}
