#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions.h"

// the second page of the window about a unit
void UnitStatusDrawPage2(void *DISPLAY) {
  UnitStatusDrawBuild(DISPLAY);
  UnitStatusDrawKinds(DISPLAY);
  UnitStatusDrawRanks(DISPLAY);
  UnitStatusDrawSkills(DISPLAY);
}
