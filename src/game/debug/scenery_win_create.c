#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/widget/list_box_record.h"
#include "game/widget/drop_box_record.h"
#include "game/proto/widget_functions.h"
#include "game/proto/debug_functions.h"
#include "game/debug/scenery_window.h"
#pragma cplusplus on
#include "game/debug/tool_window.h"

extern "C" {
extern char SCENERY_WIN_STRINGS[];
#ifdef __MWERKS__
extern u8 SCENERY_WIN_VTABLE[];
#endif

// the texts of the window
#define FOLDER SCENERY_WIN_STRINGS // "ztool/"
#define WINDOW_FILE (SCENERY_WIN_STRINGS + 7) // "bgWin.dbx"
#define WINDOW_NAME (SCENERY_WIN_STRINGS + 0x11) // "bgWin"
#define TERRAIN_LIST (SCENERY_WIN_STRINGS + 0x17) // "TerrainBox"
#define SKY_LIST (SCENERY_WIN_STRINGS + 0x22) // "SkyBox"
#define OBJ_LIST (SCENERY_WIN_STRINGS + 0x29) // "ObjBox"
#define OK_BUTTON (SCENERY_WIN_STRINGS + 0x30) // "OkBtn"
#define CANCEL_BUTTON (SCENERY_WIN_STRINGS + 0x36) // "CancelBtn"

// makes the window for the scenery of the battle preview: a box each for the terrain, the sky and the objects, "ok" and "cancel"
void *SceneryWinCreate(void *STORAGE, Layout800E8D50 *LAYOUT, s32 X, s32 Y) {
  G80375CF8 *SCREEN = TOOL_WINDOW(G80375CF8, STORAGE);

  ToolWinCreate(TOOL_BASE(SCREEN), LAYOUT, X, Y, StrConcatChars(Str(FOLDER), WINDOW_FILE), Str(WINDOW_NAME));
  TOOL_SET_VTABLE(SCREEN, SCENERY_WIN_VTABLE);
  SCREEN->TERRAIN_BOX = TOOL_CONTROL(Widget8011DB70, SCREEN, TERRAIN_LIST);
  SCREEN->SKY_BOX = TOOL_CONTROL(Widget8011DB70, SCREEN, SKY_LIST);
  SCREEN->OBJ_BOX = TOOL_CONTROL(Widget8011DB70, SCREEN, OBJ_LIST);
  TOOL_BASE(SCREEN)->START_BUTTON = SCREEN->OK = TOOL_CONTROL(Win800E4ED4, SCREEN, OK_BUTTON);
  TOOL_BASE(SCREEN)->B_BUTTON = SCREEN->CANCEL = TOOL_CONTROL(Win800E4ED4, SCREEN, CANCEL_BUTTON);
  SCREEN->OK->ON_CLICK = SceneryWinOk;
  SCREEN->CANCEL->ON_CLICK = SceneryWinCancel;
  TOOL_BASE(SCREEN)->BUTTONS[0][0] = TOOL_BUTTON(SCREEN->TERRAIN_BOX);
  TOOL_BASE(SCREEN)->BUTTONS[1][0] = TOOL_BUTTON(SCREEN->SKY_BOX);
  TOOL_BASE(SCREEN)->BUTTONS[2][0] = TOOL_BUTTON(SCREEN->OBJ_BOX);
  TOOL_BASE(SCREEN)->BUTTONS[3][0] = SCREEN->OK;
  TOOL_BASE(SCREEN)->FOCUS = TOOL_BUTTON(SCREEN->TERRAIN_BOX);
  ChildWindowTakeFocus(TOOL_BUTTON(SCREEN->TERRAIN_BOX));
  return SCREEN;
}
}
