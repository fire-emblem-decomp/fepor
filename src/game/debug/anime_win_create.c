#include "m2c/m2c_prelude.h"
#include "game/widget/list_box_record.h"
#include "game/widget/drop_box_record.h"
#include "game/proto/debug_functions.h"
#include "game/proto/debug_functions_apart.h"
#include "game/proto/widget_functions.h"
#include "game/debug/anime_window.h"
#pragma cplusplus on
#include "game/debug/tool_window.h"

extern "C" {
extern char ANIME_WIN_STRINGS[];
#ifdef __MWERKS__
extern u8 ANIME_WIN_VTABLE[];
#endif

// the texts of the window
#define FOLDER ANIME_WIN_STRINGS // "ztool/"
#define WINDOW_FILE (ANIME_WIN_STRINGS + 7) // "win2.dbx"
#define WINDOW_NAME (ANIME_WIN_STRINGS + 0x10) // "win2"
#define ANIME_LIST (ANIME_WIN_STRINGS + 0x15) // "AnimeList"
#define OK_BUTTON (ANIME_WIN_STRINGS + 0x1F) // "OkBtn"
#define LOOP_BUTTON (ANIME_WIN_STRINGS + 0x25) // "LoopBtn"
#define CANCEL_BUTTON (ANIME_WIN_STRINGS + 0x2D) // "CancelBtn"

// makes the window with the animations of the model in the battle preview
void *AnimeWinCreate(G80375B50 *STORAGE, Layout800E8D50 *LAYOUT, s32 X, s32 Y) {
  G80375B50 *SCREEN = TOOL_WINDOW(G80375B50, STORAGE);

  ToolWinCreate(TOOL_BASE(SCREEN), LAYOUT, X, Y, StrConcatChars(Str(FOLDER), WINDOW_FILE), Str(WINDOW_NAME));
  TOOL_SET_VTABLE(SCREEN, ANIME_WIN_VTABLE);
  SCREEN->LIST = TOOL_CONTROL(ListBox800DDC34, SCREEN, ANIME_LIST);
  TOOL_BASE(SCREEN)->START_BUTTON = SCREEN->OK = TOOL_CONTROL(Win800E4ED4, SCREEN, OK_BUTTON);
  SCREEN->LOOP = TOOL_CONTROL(Win800E4ED4, SCREEN, LOOP_BUTTON);
  TOOL_BASE(SCREEN)->B_BUTTON = SCREEN->CANCEL = TOOL_CONTROL(Win800E4ED4, SCREEN, CANCEL_BUTTON);
  SCREEN->OK->ON_CLICK = AnimeWinOk;
  SCREEN->LOOP->ON_CLICK = AnimeWinLoop;
  SCREEN->CANCEL->ON_CLICK = AnimeWinCancel;
  TOOL_BASE(SCREEN)->BUTTONS[0][0] = SCREEN->OK;
  TOOL_BASE(SCREEN)->BUTTONS[0][1] = SCREEN->LOOP;
  TOOL_BASE(SCREEN)->FOCUS = SCREEN->OK;
  ChildWindowTakeFocus(TOOL_BASE(SCREEN)->FOCUS);
  return SCREEN;
}
}
