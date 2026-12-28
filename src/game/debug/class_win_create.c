#include "m2c/m2c_prelude.h"
#include "game/widget/list_box_record.h"
#include "game/widget/drop_box_record.h"
#include "game/proto/debug_functions.h"
#include "game/proto/widget_functions.h"
#include "game/debug/class_window.h"
#pragma cplusplus on
#include "game/debug/tool_window.h"

extern "C" {

extern char CLASS_WIN_STRINGS[];
#ifdef __MWERKS__
extern void *CLASS_WIN_VTABLE[];
#endif

// the texts of the window
#define FOLDER CLASS_WIN_STRINGS // "ztool/"
#define WINDOW_FILE (CLASS_WIN_STRINGS + 7) // "win1.dbx"
#define WINDOW_NAME (CLASS_WIN_STRINGS + 0x10) // "win1"
#define CLASS_LIST (CLASS_WIN_STRINGS + 0x15) // "ClassList"
#define LIGHT_BOX_NAME (CLASS_WIN_STRINGS + 0x1F) // "LightBox"
#define OK_BUTTON (CLASS_WIN_STRINGS + 0x28) // "OkBtn"
#define CANCEL_BUTTON (CLASS_WIN_STRINGS + 0x2E) // "CancelBtn"

// makes the window with the models of the battle preview. start presses "ok" and b presses "cancel"
void *ClassWinCreate(G80375B40 *STORAGE, Layout800E8D50 *LAYOUT, s32 X, s32 Y) {
  G80375B40 *SCREEN = TOOL_WINDOW(G80375B40, STORAGE);

  ToolWinCreate(TOOL_BASE(SCREEN), LAYOUT, X, Y, StrConcatChars(Str(FOLDER), WINDOW_FILE), Str(WINDOW_NAME));
  TOOL_SET_VTABLE(SCREEN, CLASS_WIN_VTABLE);
  SCREEN->LIST = TOOL_CONTROL(ListBox800DDC34, SCREEN, CLASS_LIST);
  SCREEN->LIGHT_BOX = TOOL_CONTROL(Widget8011DB70, SCREEN, LIGHT_BOX_NAME);
  TOOL_BASE(SCREEN)->START_BUTTON = SCREEN->OK = TOOL_CONTROL(Win800E4ED4, SCREEN, OK_BUTTON);
  TOOL_BASE(SCREEN)->B_BUTTON = SCREEN->CANCEL = TOOL_CONTROL(Win800E4ED4, SCREEN, CANCEL_BUTTON);
  SCREEN->OK->ON_CLICK = ClassWinOk;
  SCREEN->CANCEL->ON_CLICK = ClassWinCancel;
  TOOL_BASE(SCREEN)->BUTTONS[0][0] = SCREEN->OK;
  TOOL_BASE(SCREEN)->FOCUS = SCREEN->OK;
  ChildWindowTakeFocus(TOOL_BASE(SCREEN)->FOCUS);
  return SCREEN;
}
}
