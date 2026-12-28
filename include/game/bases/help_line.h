// the help line of the base's screens where a unit builds it by hand under mwcc. needs c++ mode and game_new.h
#ifndef GAME_HELP_LINE_H
#define GAME_HELP_LINE_H
#include "game/bases/bases_help_window.h"
#include "game/menu/ui_constructors.h"
#ifdef __MWERKS__
#include "game/menu/ref_window_vtbl.h"
#include "game/bases/help_line_vtbl.h"
#include "game/native_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"

// a unit that has its 1 under a name defines this before the include
#ifndef HELP_LINE_ONE
#define HELP_LINE_ONE (1.0f)
#endif
#define HELP_LINE_TABLE(LINE, TABLE) (*(const void **)(LINE) = (TABLE))
// what new V8029DD78(0, 0x190, 0x260, 0x30, LAYER, 1.0f) does, one step for each class. the table of the last one still has the
// name lbl_8029DD78
static inline void help_line_base(V8029DD78 *LINE) {
  HELP_LINE_TABLE(LINE, __vt__9V80299D84);
  LINE->REFERENCES = 0;
}
static inline void help_line_window(V8029DD78 *LINE, s16 LAYER) {
  help_line_base(LINE);
  HELP_LINE_TABLE(LINE, VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298));
  LINE->ID = -1;
  LINE->LEFT = 0;
  LINE->TOP = 0x190;
  LINE->RIGHT = 0x260;
  LINE->BOTTOM = 0x1C0;
  LINE->CLIENT_LEFT = 0;
  LINE->CLIENT_TOP = 0;
  LINE->CLIENT_RIGHT = 0x260;
  LINE->CLIENT_BOTTOM = 0x30;
  LINE->ROOT_X = 0;
  LINE->ROOT_Y = 0;
  LINE->F1E = 0xFF;
  LINE->F1F = 0xFF;
  LINE->F20 = 0xFF;
  LINE->F21 = 0xFF;
  LINE->DEPTH = LAYER;
  LINE->MOVE_TICKS = 0;
  LINE->ZOOM = HELP_LINE_ONE;
  LINE->OPACITY = HELP_LINE_ONE;
  LINE->BRIGHTNESS = HELP_LINE_ONE;
  LINE->DRAW_FLAGS = 0;
  LINE->PARENT = 0;
}
static inline void help_line_label(V8029DD78 *LINE, s16 LAYER) {
  help_line_window(LINE, LAYER);
  HELP_LINE_TABLE(LINE, VTABLE_ADDRESS_8028EBE0(__vt__9V8029DDA4));
  LINE->LABEL.size = 0;
  LINE->LABEL.cap = 0;
  LINE->LABEL.data = 0;
  LINE->LABEL.cap = 0;
  LINE->ALIGN = LABEL_LEFT;
  LINE->COLOR = 1;
  LINE->MARGIN_LEFT = 0;
  LINE->MARGIN_TOP = 0;
  LINE->MARGIN_RIGHT = 0;
  LINE->F54 = 0;
}
static inline void init_help_line(V8029DD78 *LINE, s16 LAYER) {
  help_line_label(LINE, LAYER);
  HELP_LINE_TABLE(LINE, VTABLE_ADDRESS_8028EBE0(lbl_8029DD78));
  LINE->STYLE = 1;
  LINE->MARGIN_LEFT = 0x30;
  LINE->MARGIN_RIGHT = 0x30;
}
#endif
#endif
