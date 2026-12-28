// how the windows of the battle preview are put together, for their constructors in c++ units. a window is a record that begins with
// Menu800D7AA0 for mwcc and a class made from it on the host
#ifndef GAME_TOOL_WINDOW_H
#define GAME_TOOL_WINDOW_H

#include "game/str.h"
#include "game/widget/list_box_record.h"
#include "game/widget/drop_box_record.h"
#include "game/proto/tool_win_create.h"
#include "game/proto/tool_win_find.h"

#ifdef __MWERKS__
#include "game/proto/battle_scene.h"
// the window in this memory
#define TOOL_WINDOW(T, STORAGE) ((T *)(STORAGE))
#define TOOL_BASE(SCREEN) (&(SCREEN)->PREFIX)
#define TOOL_SET_VTABLE(SCREEN, TABLE) ((SCREEN)->PREFIX.VT = (void *)(TABLE))
// the button or box NAME of the window, of the class T
#define TOOL_CONTROL(T, SCREEN, NAME) ((T *)ToolWinFind(&(SCREEN)->PREFIX, Str(NAME)))
#define TOOL_BUTTON(BOX) ((Win800E4ED4 *)(BOX))
#else
#include "game/str_class_views.h"
#include "game/debug/preview_controls.h"
#define TOOL_WINDOW(T, STORAGE) (new (static_cast<void *>(STORAGE)) T())
#define TOOL_BASE(SCREEN) (SCREEN)
#define TOOL_SET_VTABLE(SCREEN, TABLE)
#define TOOL_CONTROL(T, SCREEN, NAME) port_preview_control<T>(SCREEN, NAME)
#define TOOL_BUTTON(BOX) (BOX)

PORT_CPP_BEGIN
inline Menu800D7AA0 *ToolWinCreate(Menu800D7AA0 *WINDOW, Layout800E8D50 *LAYOUT, s32 X, s32 Y, const Str &FILE, const Str &NAME) {
  const StrRaw FILE_TEXT = port_str_view(FILE), NAME_TEXT = port_str_view(NAME);
  return ToolWinCreate(WINDOW, LAYOUT, X, Y, &FILE_TEXT, &NAME_TEXT);
}
PORT_CPP_END
#endif

#endif
