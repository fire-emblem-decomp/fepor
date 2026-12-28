#ifndef GAME_MENU_ITEM_WORK_H
#define GAME_MENU_ITEM_WORK_H

#include "game/system/proc_view.h"
#include "game/menu/class_tags.h"

#ifndef __MWERKS__
#ifdef __cplusplus
class Item8028E4B4;
#else
typedef struct Item8028E4B4 Item8028E4B4;
#endif
#endif

// what an item says about itself when the menu is built. MENU_ITEM_FIRST is a normal item the cursor starts on. an enum would
// change the code of a choice between two of them
#define MENU_ITEM_NORMAL 0
#define MENU_ITEM_FIRST 1
#define MENU_ITEM_GREY 2
#define MENU_ITEM_HIDDEN 3

typedef struct MenuItemWork {
  s16 X;
  s16 Y;
  union {
    void *HANDLER;
    Item8028E4B4 *MODEL;
  };
  // the cursor is on it
  u8 SELECTED;
  // a MENU_ITEM value
  u8 STATE;
  // its place in the list of the model and among the items that show
  u8 SOURCE_INDEX;
  u8 MENU_INDEX;
  s32 F3C; // (inferred)
} MenuItemWork;

PROC_VIEW(MenuItemProc, MenuItemWork)
PORT_LAYOUT(MenuItemWork_position_check, PORT_OFFSET(MenuItemProc, W.X) == 0x30 && PORT_OFFSET(MenuItemProc, W.Y) == 0x32 &&
  PORT_OFFSET(MenuItemProc, W.HANDLER) == 0x34 && PORT_OFFSET(MenuItemProc, W.SOURCE_INDEX) == 0x3a &&
  PORT_OFFSET(MenuItemProc, W.MENU_INDEX) == 0x3b && PORT_OFFSET(MenuItemProc, W.F3C) == 0x3c)
#ifdef __MWERKS__
PORT_LAYOUT(MenuItemWorkSize, sizeof(MenuItemWork) == 0x10)
#endif

#endif
