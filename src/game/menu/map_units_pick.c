#include "m2c/m2c_prelude.h"
#include "game/proto/unit_list.h"
#include "game/proto/menu.h"
#include "game/menu/menu_work.h"

// a on units in the map menu: opens the list of units
s32 MapUnitsPick(struct Item8029116C *MODEL, Proc802B0BB8 *MENU) {
  UnitListOpenArmy(0, MenuGetFirst(MENU)->PARENT);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
