#ifndef INCLUDE_GAME_PREVIEW_CONTROLS_H
#define INCLUDE_GAME_PREVIEW_CONTROLS_H

// host-only helpers the preview screens share, the native code reaches the same widgets through the layout
#ifndef __MWERKS__
#include "game/widget/layout_functions.h"
#include "game/debug/tool_window_menu.h"

struct Widget800DFFEC;
struct ListBox800DDC34;

PORT_C_ENTRY struct Widget800DFFEC *port_preview_find(Menu800D7AA0 *MENU, const char *NAME);
PORT_C_ENTRY void port_preview_list_append(struct ListBox800DDC34 *LIST, StrRaw *TEXT, uptr VALUE);

#ifdef __cplusplus
PORT_CPP_BEGIN
template<class T>
T *port_preview_control(Menu800D7AA0 *MENU, const char *NAME) {
  return dynamic_cast<T *>(port_preview_find(MENU, NAME));
}
PORT_CPP_END
#endif
#endif

#endif
