#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/widget/list_box_record.h"
#include "game/widget/drop_box_record.h"
#include "game/proto/widget_functions.h"
#include "game/proto/debug_functions.h"
#include "game/proto/debug_functions_apart.h"
#include "game/debug/tool_window_lists.h"
#pragma cplusplus on
#include "game/debug/tool_window.h"

extern "C" {
extern char TEXTURE_WIN_STRINGS[];
#ifdef __MWERKS__
extern u8 TEXTURE_WIN_VTABLE[];
#endif

// the texts of the window
#define FOLDER TEXTURE_WIN_STRINGS // "ztool/"
#define WINDOW_FILE (TEXTURE_WIN_STRINGS + 7) // "texWin.dbx"
#define WINDOW_NAME (TEXTURE_WIN_STRINGS + 0x12) // "texWin"
#define LIST_NAME (TEXTURE_WIN_STRINGS + 0x19) // "TextureList"
#define OK_BUTTON (TEXTURE_WIN_STRINGS + 0x25) // "OkBtn"
#define CANCEL_BUTTON (TEXTURE_WIN_STRINGS + 0x2B) // "CancelBtn"

// makes the window with the textures of the battle preview. start presses "ok" and b presses "cancel"
MenuList800D7E98 *TextureWinCreate(MenuList800D7E98 *STORAGE, Layout800E8D50 *LAYOUT, s32 X, s32 Y) {
  Menu801091F0 *SCREEN = TOOL_WINDOW(Menu801091F0, STORAGE);

  ToolWinCreate(TOOL_BASE(SCREEN), LAYOUT, X, Y, StrConcatChars(Str(FOLDER), WINDOW_FILE), Str(WINDOW_NAME));
  TOOL_SET_VTABLE(SCREEN, TEXTURE_WIN_VTABLE);
  SCREEN->LIST = TOOL_CONTROL(ListBox800DDC34, SCREEN, LIST_NAME);
  TOOL_BASE(SCREEN)->START_BUTTON = SCREEN->OK = TOOL_CONTROL(Win800E4ED4, SCREEN, OK_BUTTON);
  TOOL_BASE(SCREEN)->B_BUTTON = SCREEN->CANCEL = TOOL_CONTROL(Win800E4ED4, SCREEN, CANCEL_BUTTON);
  SCREEN->OK->ON_CLICK = TextureWinOk;
  SCREEN->CANCEL->ON_CLICK = TextureWinCancel;
  TOOL_BASE(SCREEN)->FOCUS = TOOL_BASE(SCREEN)->START_BUTTON;
  ChildWindowTakeFocus(TOOL_BASE(SCREEN)->FOCUS);
  return SCREEN;
}
}
