#include "m2c/m2c_prelude.h"
#include "game/proto/menu.h"
#include "game/proto/menu_functions.h"
#pragma cplusplus on
#include "game/menu/map_menu_object.h"
#include "game/map/mind_record.h"
#include "game/map/mind_ids.h"

// opens the menu of the map, for a tile without a unit
extern "C" void MapMenuOpen(Proc802B0BB8 *PARENT) {
  lbl_802F99A8.MODE = MIND_NONE;
  MenuOpen(&MapMenuModel, PARENT, 0);
}
