#include "m2c/m2c_prelude.h"
#ifndef __MWERKS__
#pragma cplusplus on
#endif
#include "game/debug/tool_window_lists.h"
#include "game/proto/debug_functions.h"
#include "game/proto/widget_functions.h"

// shows a window of the battle preview
void ToolWinShow(void *OBJECT) {
  Menu800D7AA0 *WINDOW = (Menu800D7AA0 *)OBJECT;
  WidgetShow(WINDOW->WINDOW);
  WINDOW->ACTIVE = 1;
}
