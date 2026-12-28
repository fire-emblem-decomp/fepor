#include "m2c/m2c_prelude.h"
#include "game/menu/unit_status_display.h"
#include "game/proto/menu_functions.h"
#pragma force_active off

// the first page's panel with the stats, at a whole pixel
void UnitStatusDrawStats(Disp8008A00C *WINDOW) {
  DrawStats(WINDOW->UNIT, (s32)WINDOW->PAGE_X, (s32)WINDOW->PAGE_Y);
}
