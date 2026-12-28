#include "m2c/m2c_prelude.h"
#include "game/proto/menu.h"
#pragma cplusplus on
#include "game/menu/item_menu_objects.h"
#include "game/map/mind_record.h"

// opens the command menu
extern "C" void CommandMenuOpen(Proc802B0BB8 *PARENT) {
  lbl_802F99A8.MODE = MIND_NONE;
  MenuOpen(&lbl_803756DC, PARENT, 0);
}
