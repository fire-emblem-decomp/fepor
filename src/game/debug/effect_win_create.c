#include "game/byte_pointer_vtbl.h"
#include "m2c/m2c_prelude.h"
#ifndef __MWERKS__
#pragma cplusplus on
#include "game/widget/desktop_widget.h"
#include "game/widget/list_box_record.h"
#endif
#include "game/proto/tool_win_create.h"
#ifndef __MWERKS__
#include "game/debug/preview_controls.h"
#endif
#include "game/proto/widget_functions.h"
#include "game/proto/debug_functions.h"
#include "game/proto/debug_functions_apart.h"
#include "game/proto/battle_scene.h"
#include "game/proto/tool_win_find.h"

#ifndef __MWERKS__
#include "game/str_lifecycle.h"
#endif
#include "game/debug/tool_window_lists.h"

#ifdef __MWERKS__
void __ct__3StrFPCcRC5Alloc(StrRaw *s, const char *t, void *al);
void __dt__3StrFv(StrRaw *arg0, s16 arg1);
#define MENU_TEXT_INIT(D, S, A) __ct__3StrFPCcRC5Alloc(D, S, A)
#else
#define MENU_TEXT_INIT(D, S, A) __ct__3StrFPCcRC5Alloc(D, S, NULL)
#endif

PORT_C_BEGIN
extern char lbl_80280BF0[];
PORT_C_END
#ifdef __MWERKS__
extern u8 lbl_8029DB98[];
#endif

// the texts of the window
#define FOLDER lbl_80280BF0 // "ztool/"
#define WINDOW_FILE (lbl_80280BF0 + 7) // "effectWin.dbx"
#define WINDOW_NAME (lbl_80280BF0 + 0x15) // "effectWin"
#define EFFECT_LIST (lbl_80280BF0 + 0x1F) // "EffectList"
#define OK_BUTTON (lbl_80280BF0 + 0x2A) // "OkBtn"
#define CANCEL_BUTTON (lbl_80280BF0 + 0x30) // "CancelBtn"

// makes the window with the effects of the battle editor: the list, "ok" and "cancel"
MenuList800D7E98 *EffectWinCreate(MenuList800D7E98 *STORAGE, void *LAYOUT, s32 X, s32 Y) {
#ifdef __MWERKS__
#define SCREEN STORAGE
  StrRaw FOLDER_TEXT;
  StrRaw FILE_TEXT;
  StrRaw NAME_TEXT;
  StrRaw LIST_TEXT;
  StrRaw OK_TEXT;
  StrRaw CANCEL_TEXT;
  u8 ALLOCATOR_1[4];
  u8 ALLOCATOR_2[4];
  u8 ALLOCATOR_3[4];
  u8 ALLOCATOR_4[4];
  u8 ALLOCATOR_5[4];

  MENU_TEXT_INIT(&FOLDER_TEXT, FOLDER, ALLOCATOR_1);
  StrConcatChars(&FILE_TEXT, &FOLDER_TEXT, WINDOW_FILE);
  MENU_TEXT_INIT(&NAME_TEXT, WINDOW_NAME, ALLOCATOR_2);
  ToolWinCreate(&SCREEN->PREFIX, LAYOUT, X, Y, &FILE_TEXT, &NAME_TEXT);
  __dt__3StrFv(&NAME_TEXT, -1);
  __dt__3StrFv(&FILE_TEXT, -1);
  __dt__3StrFv(&FOLDER_TEXT, -1);
  SCREEN->PREFIX.VT = STATIC_VTABLE(lbl_8029DB98);
  MENU_TEXT_INIT(&LIST_TEXT, EFFECT_LIST, ALLOCATOR_3);
  SCREEN->LIST = ToolWinFind(&SCREEN->PREFIX, &LIST_TEXT);
  __dt__3StrFv(&LIST_TEXT, -1);
  MENU_TEXT_INIT(&OK_TEXT, OK_BUTTON, ALLOCATOR_4);
  SCREEN->PREFIX.START_BUTTON = SCREEN->OK = ToolWinFind(&SCREEN->PREFIX, &OK_TEXT);
  __dt__3StrFv(&OK_TEXT, -1);
  MENU_TEXT_INIT(&CANCEL_TEXT, CANCEL_BUTTON, ALLOCATOR_5);
  SCREEN->PREFIX.B_BUTTON = SCREEN->CANCEL = ToolWinFind(&SCREEN->PREFIX, &CANCEL_TEXT);
  __dt__3StrFv(&CANCEL_TEXT, -1);
  SCREEN->OK->ON_CLICK = EffectWinOk;
  SCREEN->CANCEL->ON_CLICK = EffectWinCancel;
  SCREEN->PREFIX.x14 = SCREEN->OK;
  SCREEN->PREFIX.FOCUS = SCREEN->OK;
  ChildWindowTakeFocus(SCREEN->PREFIX.FOCUS);
#undef SCREEN
#else
  Menu8015273C *SCREEN = new (static_cast<void *>(STORAGE)) Menu8015273C();
  StrRaw FOLDER_TEXT, FILE_TEXT, NAME_TEXT;
  port_str_init(&FOLDER_TEXT, FOLDER);
  StrConcatChars(&FILE_TEXT, &FOLDER_TEXT, WINDOW_FILE);
  port_str_init(&NAME_TEXT, WINDOW_NAME);
  ToolWinCreate(SCREEN, static_cast<Layout800E8D50 *>(LAYOUT), X, Y, &FILE_TEXT, &NAME_TEXT);
  port_str_destroy(&NAME_TEXT, -1);
  port_str_destroy(&FILE_TEXT, -1);
  port_str_destroy(&FOLDER_TEXT, -1);
  SCREEN->LIST = dynamic_cast<ListBox800DDC34 *>(port_preview_find(SCREEN, EFFECT_LIST));
  SCREEN->OK = dynamic_cast<Win800E4ED4 *>(port_preview_find(SCREEN, OK_BUTTON));
  SCREEN->CANCEL = dynamic_cast<Win800E4ED4 *>(port_preview_find(SCREEN, CANCEL_BUTTON));
  SCREEN->OK->ON_CLICK = EffectWinOk;
  SCREEN->CANCEL->ON_CLICK = EffectWinCancel;
  SCREEN->START_BUTTON = SCREEN->OK;
  SCREEN->B_BUTTON = SCREEN->CANCEL;
  SCREEN->BUTTONS[0][0] = SCREEN->OK;
  SCREEN->FOCUS = SCREEN->OK;
  ChildWindowTakeFocus(SCREEN->FOCUS);
#endif
  return STORAGE;
}
