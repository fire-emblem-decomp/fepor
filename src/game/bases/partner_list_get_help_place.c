#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/bases/support_partner_window.h"
#include "game/menu/window_record_view.h"
#include "game/menu/window_client_position.h"

#ifdef __MWERKS__
static inline s32 row_top(s32 TOP, const V8029F83C *WINDOW) {
  return TOP + WINDOW->MARGIN_Y;
}
#endif

// where the help window points to, the row the hand is on
#pragma opt_propagation off
extern "C" void PartnerListGetHelpPlace(Pos__10 *PLACE, const V8029F83C *WINDOW) {
#ifdef __MWERKS__
  Pt8014071C OUT;
  Pt8014071C POSITION;
  s32 SELECTED = WINDOW->SELECTED;
  s32 TOP = row_top(WINDOW->ROW_HEIGHT * SELECTED, WINDOW);
  POSITION.X = WINDOW->MARGIN_X;
  POSITION.Y = TOP;
  *PLACE = *WindowToScreen(WINDOW_RECORD(WINDOW), &OUT, &POSITION);
#else
  *PLACE = window_client_position(WINDOW, WINDOW->MARGIN_X, WINDOW->ROW_HEIGHT * WINDOW->SELECTED + WINDOW->MARGIN_Y);
#endif
}
