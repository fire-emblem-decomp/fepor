#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions.h"
#include "game/proto/unit_status.h"

// the third page of the window about a unit
void UnitStatusDrawPage3(void *DISPLAY) {
  UnitStatusDrawAffinity(DISPLAY);
  UnitStatusDrawRhythm(DISPLAY);
  UnitStatusDrawOrder(DISPLAY);
  UnitStatusDrawBonus(DISPLAY);
  UnitStatusDrawSupports(DISPLAY);
}
