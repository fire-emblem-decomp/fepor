#include "m2c/m2c_prelude.h"
#pragma cplusplus on

#include "game/menu/ui_constructors.h"
#include "game/menu/window_client_position.h"

#ifdef __MWERKS__
extern "C" {
// where the help window points to on the screen, the item the hand is on
PORT_C_ENTRY void BagCursorPosition(Pos__10 *OUT, const V8029DCD8 *BAG) {
  s16 X, Y;
  s16 SELECTED = BAG->SELECTED;
  if (SELECTED < 0) {
    Y = 0;
    X = 0;
  } else {
    s32 TOP = SELECTED * BAG->ROW_HEIGHT;
    X = BAG->MARGIN_X;
    Y = TOP + BAG->MARGIN_Y;
    if (SELECTED >= 4 && SELECTED <= 7) {
      Y += BAG->items_gap();
    }
  }
  window_client_position_out(OUT, BAG, X, Y);
}
}
#endif

#include "game/proto/bag_cursor_position_slot.h"
