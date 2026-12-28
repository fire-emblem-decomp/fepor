#include "game/byte_pointer_vtbl.h"
#include "m2c/m2c_prelude.h"
#include "game/proto/tex_db.h"
#include "game/proto/layout.h"
#ifndef __MWERKS__
#include "game/proto/debug_functions.h"
#include "game/proto/widget_functions_apart.h"
#include "game/widget/desktop_widget.h"
#include "game/widget/layout_record.h"
#include "game/widget/res_iface.h"
#endif
#pragma use_lmw_stmw on
#pragma cplusplus on
#include "game/proto/str_chars.h"
#include "game/debug/tool_window_lists.h"
#include "game/proto/tool_win_create.h"
#ifdef __MWERKS__
#include "game/widget/desktop_widget.h"
#include "game/widget/layout_record.h"
#endif
extern "C" {
#ifdef __MWERKS__
void LayoutAddFile(void *LAYOUT, void *FILE);

u8 WidgetIsShown(void *OBJECT);
extern u8 TOOL_WIN_VTABLE[];
#endif
extern u8 STR_WINDOW[]; // "Window"

// makes a window of the battle preview: reads its FILE into the layout, finds the window NAME there and puts it at X and Y. the
// class of the window adds the buttons
#ifdef __MWERKS__
Menu800D7AA0 *ToolWinCreate(Menu800D7AA0 *WINDOW, Layout800E8D50 *LAYOUT, sptr X, sptr Y, const Str &FILE, const Str &NAME) {
  int i;
  int j;

  WINDOW->VT = STATIC_VTABLE(TOOL_WIN_VTABLE);
  LayoutAddFile(LAYOUT, (void *)&FILE);
  WINDOW->WINDOW = (Win800E4ED4 *)LAYOUT->v2((const char *)STR_WINDOW, StrChars(&NAME));
  ((Win800E4ED4Input *)WINDOW->WINDOW)->v9(X, Y);
  WINDOW->ROW = 0;
  WINDOW->COLUMN = 0;
  WINDOW->ACTIVE = WidgetIsShown(WINDOW->WINDOW);
  for (i = 0; i < TOOL_GRID_SIZE; i++) {
    for (j = 0; j < TOOL_GRID_SIZE; j++) {
      WINDOW->BUTTONS[i][j] = 0;
    }
  }
  WINDOW->FOCUS = 0;
  WINDOW->START_BUTTON = 0;
  WINDOW->B_BUTTON = 0;
  WINDOW->A_HELD = 0;
  return WINDOW;
}
#else
Menu800D7AA0 *ToolWinCreate(Menu800D7AA0 *WINDOW, Layout800E8D50 *LAYOUT, s32 X, s32 Y, const StrRaw *FILE, const StrRaw *NAME) {
  LayoutAddFile(LAYOUT, FILE);
  WINDOW->WINDOW = dynamic_cast<Win800E4ED4 *>(LAYOUT->v2(reinterpret_cast<const char *>(STR_WINDOW), NAME->data));
  WINDOW->WINDOW->v9(X, Y);
  WINDOW->ACTIVE = WINDOW->WINDOW->SHOW;
  return WINDOW;
}
#endif
}

#ifndef __MWERKS__
extern "C" void __dl__FPv(void *OBJECT);

Menu800D7AA0::Menu800D7AA0()
  : COLUMN(0), ROW(0), A_HELD(0), WINDOW(NULL), BUTTONS{}, FOCUS(NULL), START_BUTTON(NULL), B_BUTTON(NULL), ACTIVE(0) {}

void Menu800D7AA0::operator delete(void *OBJECT) {
  __dl__FPv(OBJECT);
}

void Menu800D7AA0::v1(u32 HELD, u32 PRESSED, u32 REPEAT) {
  ToolWinInput(this, HELD, PRESSED, REPEAT);
}
#endif
