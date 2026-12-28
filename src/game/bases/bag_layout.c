#include "m2c/m2c_prelude.h"
#include "game/menu/window_record.h"

// lays out the bag of the unit screens, eight rows below a line with the unit's name
void BagLayout(Win8029C298 *WINDOW) {
  WINDOW->CLIENT_LEFT = 2;
  WINDOW->CLIENT_TOP = 0x1A;
  WINDOW->CLIENT_RIGHT = 0x106;
  WINDOW->CLIENT_BOTTOM = 0x12A;
}
