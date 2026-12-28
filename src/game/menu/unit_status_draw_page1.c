#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions.h"

// the first page of the window about a unit
void UnitStatusDrawPage1(void *DISPLAY) {
  UnitStatusDrawStats(DISPLAY);
  UnitStatusDrawBattleValues(DISPLAY);
  UnitStatusDrawItems(DISPLAY);
}
