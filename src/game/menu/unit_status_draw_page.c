#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_literals.h"
#include "game/menu/unit_status_literals.h"
#include "game/proto/menu_functions.h"
#include "game/proto/Prim2D.h"
#include "game/menu/unit_status_display.h"

// draws the page of the window about a unit that is open
void UnitStatusDrawPage(Disp8008A00C *DISPLAY) {
  u8 PAGE;

  Gfx2DStateBegin();
  Gfx2DStateAlpha(DISPLAY->PAGE_ALPHA);
  Gfx2DStateTransform(lbl_80377738, lbl_80377738, lbl_80377920, lbl_80377750);
  Gfx2DStateEnd();
  PAGE = DISPLAY->PAGE;
  switch ((s8) PAGE) {
  case 0:
    UnitStatusDrawPage1(DISPLAY);
    return;
  case 1:
    UnitStatusDrawPage2(DISPLAY);
    return;
  case 2:
    UnitStatusDrawPage3(DISPLAY);
    return;
  }
}
