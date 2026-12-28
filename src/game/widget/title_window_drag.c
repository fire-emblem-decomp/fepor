#include "m2c/m2c_prelude.h"

#include "game/widget/desktop_widget.h"

// drags the window
void TitleWindowDrag(Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  WINDOW->HOMEX = X + (WINDOW->PRESS_LEFT - WINDOW->PRESS_X);
  WINDOW->HOMEY = Y + (WINDOW->PRESS_SCROLL_Y - WINDOW->PRESS_Y);
}
