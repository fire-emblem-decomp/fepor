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
extern char WEAPON_WIN_STRINGS[];
#ifdef __MWERKS__
extern u8 WEAPON_WIN_VTABLE[];
#endif

// the texts of the window
#define FOLDER WEAPON_WIN_STRINGS // "ztool/"
#define WINDOW_FILE (WEAPON_WIN_STRINGS + 7) // "wpWin.dbx"
#define WINDOW_NAME (WEAPON_WIN_STRINGS + 0x11) // "wpWin"
#define LIST_NAME (WEAPON_WIN_STRINGS + 0x17) // "WeaponList"
#define OK_BUTTON (WEAPON_WIN_STRINGS + 0x22) // "OkBtn"
#define CANCEL_BUTTON (WEAPON_WIN_STRINGS + 0x28) // "CancelBtn"

// makes the window with the weapons of the battle preview. start presses "ok" and b presses "cancel"
void *WeaponWinCreate(MenuList800D7E98 *STORAGE, Layout800E8D50 *LAYOUT, s32 X, s32 Y) {
  Menu80108F60 *SCREEN = TOOL_WINDOW(Menu80108F60, STORAGE);

  ToolWinCreate(TOOL_BASE(SCREEN), LAYOUT, X, Y, StrConcatChars(Str(FOLDER), WINDOW_FILE), Str(WINDOW_NAME));
  TOOL_SET_VTABLE(SCREEN, WEAPON_WIN_VTABLE);
  SCREEN->LIST = TOOL_CONTROL(ListBox800DDC34, SCREEN, LIST_NAME);
  TOOL_BASE(SCREEN)->START_BUTTON = SCREEN->OK = TOOL_CONTROL(Win800E4ED4, SCREEN, OK_BUTTON);
  TOOL_BASE(SCREEN)->B_BUTTON = SCREEN->CANCEL = TOOL_CONTROL(Win800E4ED4, SCREEN, CANCEL_BUTTON);
  SCREEN->OK->ON_CLICK = WeaponWinOk;
  SCREEN->CANCEL->ON_CLICK = WeaponWinCancel;
  TOOL_BASE(SCREEN)->BUTTONS[0][0] = SCREEN->OK;
  TOOL_BASE(SCREEN)->FOCUS = SCREEN->OK;
  ChildWindowTakeFocus(TOOL_BASE(SCREEN)->FOCUS);
  return SCREEN;
}
}
