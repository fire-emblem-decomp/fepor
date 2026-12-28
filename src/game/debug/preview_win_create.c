#include "m2c/m2c_prelude.h"
#include "game/widget/list_box_record.h"
#include "game/widget/drop_box_record.h"
#include "game/proto/debug_functions.h"
#include "game/proto/debug_functions_apart.h"
#include "game/proto/widget_functions.h"
#include "game/debug/tool_window_lists.h"
#pragma cplusplus on
#include "game/debug/tool_window.h"

extern "C" {
extern char PREVIEW_WIN_STRINGS[];
#ifdef __MWERKS__
extern u8 PREVIEW_WIN_VTABLE[];
#endif

// the texts of the window
#define FOLDER PREVIEW_WIN_STRINGS // "ztool/"
#define WINDOW_FILE (PREVIEW_WIN_STRINGS + 7) // "win0.dbx"
#define WINDOW_NAME (PREVIEW_WIN_STRINGS + 0x10) // "PreviewWin"
#define START_BUTTON (PREVIEW_WIN_STRINGS + 0x1B) // "StartBtn"
#define WEAPON_BUTTON (PREVIEW_WIN_STRINGS + 0x24) // "WeaponBtn"
#define TEXTURE_BUTTON (PREVIEW_WIN_STRINGS + 0x2E) // "TextureBtn"
#define EFFECT_BUTTON (PREVIEW_WIN_STRINGS + 0x39) // "EffectBtn"
#define BG_BUTTON (PREVIEW_WIN_STRINGS + 0x43) // "BgBtn"
#define BATTLE_BUTTON (PREVIEW_WIN_STRINGS + 0x49) // "BattleBtn"
#define EXIT_BUTTON (PREVIEW_WIN_STRINGS + 0x53) // "ExitBtn"

// makes the first window of the battle preview, a row of seven buttons
void *PreviewWinCreate(MenuObj800D7E98 *STORAGE, Layout800E8D50 *LAYOUT, s32 X, s32 Y) {
  MenuObj800D7E98 *SCREEN = TOOL_WINDOW(MenuObj800D7E98, STORAGE);

  ToolWinCreate(TOOL_BASE(SCREEN), LAYOUT, X, Y, StrConcatChars(Str(FOLDER), WINDOW_FILE), Str(WINDOW_NAME));
  TOOL_SET_VTABLE(SCREEN, PREVIEW_WIN_VTABLE);
  SCREEN->START = TOOL_CONTROL(Win800E4ED4, SCREEN, START_BUTTON);
  SCREEN->WEAPON = TOOL_CONTROL(Win800E4ED4, SCREEN, WEAPON_BUTTON);
  SCREEN->TEXTURE = TOOL_CONTROL(Win800E4ED4, SCREEN, TEXTURE_BUTTON);
  SCREEN->EFFECT = TOOL_CONTROL(Win800E4ED4, SCREEN, EFFECT_BUTTON);
  SCREEN->BG = TOOL_CONTROL(Win800E4ED4, SCREEN, BG_BUTTON);
  SCREEN->BATTLE = TOOL_CONTROL(Win800E4ED4, SCREEN, BATTLE_BUTTON);
  SCREEN->EXIT = TOOL_CONTROL(Win800E4ED4, SCREEN, EXIT_BUTTON);
  SCREEN->START->ON_CLICK = PreviewWinStart;
  SCREEN->WEAPON->ON_CLICK = PreviewWinWeapon;
  SCREEN->TEXTURE->ON_CLICK = PreviewWinTexture;
  SCREEN->EFFECT->ON_CLICK = PreviewWinEffect;
  SCREEN->BG->ON_CLICK = PreviewWinBg;
  SCREEN->BATTLE->ON_CLICK = PreviewWinBattle;
  SCREEN->EXIT->ON_CLICK = PreviewWinExit;
  TOOL_BASE(SCREEN)->BUTTONS[0][0] = SCREEN->START;
  TOOL_BASE(SCREEN)->BUTTONS[0][1] = SCREEN->WEAPON;
  TOOL_BASE(SCREEN)->BUTTONS[0][2] = SCREEN->EFFECT;
  TOOL_BASE(SCREEN)->BUTTONS[0][3] = SCREEN->TEXTURE;
  TOOL_BASE(SCREEN)->BUTTONS[0][4] = SCREEN->BG;
  TOOL_BASE(SCREEN)->BUTTONS[0][5] = SCREEN->BATTLE;
  TOOL_BASE(SCREEN)->BUTTONS[0][6] = SCREEN->EXIT;
  TOOL_BASE(SCREEN)->FOCUS = SCREEN->START;
  ChildWindowTakeFocus(SCREEN->START);
  return SCREEN;
}
}
