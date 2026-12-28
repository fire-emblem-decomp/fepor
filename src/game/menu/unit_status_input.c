#include "m2c/m2c_prelude.h"
#include "game/menu/unit_status_work.h"
#include "game/proto/menu_functions.h"

// the buttons in the window about a unit: while the player looks at its pages, and while the hand goes from value to value for
// the help
void UnitStatusInput(void *PROC) {
  switch (((UnitStatusProc *)PROC)->W.DISPLAY->MODE) {
  case 0:
    UnitStatusPageInput(PROC);
    break;
  case 1:
    UnitStatusHelpInput(PROC);
    break;
  }
}
