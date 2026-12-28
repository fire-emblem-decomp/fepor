#ifndef GAME_MENU_WORK_H
#define GAME_MENU_WORK_H

#include "game/system/proc_view.h"
#include "game/menu/class_tags.h"

#ifndef __MWERKS__
#ifdef __cplusplus
class Menu8028E500;
#else
typedef struct Menu8028E500 Menu8028E500;
#endif
#endif

// what the button slots of a menu and of its items answer, any of them together. the close bits end the menu that asked, or it
// and all the menus it was opened from
#define MENU_CLOSE 0x1
#define MENU_CLOSE_ALL 0x2
#define MENU_SOUND_SELECT 0x4
#define MENU_SOUND_CANCEL 0x8
#define MENU_SOUND_MISS 0x10
#define MENU_HELP_OPEN 0x20
#define MENU_HELP_CLOSE 0x40

typedef enum MenuState { MENU_STATE_OPEN, MENU_STATE_OPENING, MENU_STATE_CLOSING } MenuState;

typedef struct MenuWork {
  s16 X;
  s16 Y;
  s16 WIDTH;
  s16 HEIGHT;
  // where the cursor is drawn, it follows the item in steps. below 0 before the first time
  s16 CURSOR_X;
  s16 CURSOR_Y;
  union {
    void *MENU;
    Menu8028E500 *MODEL;
  };
  // the processes of the items that show
  u8 ITEM_INDICES[32];
  s8 ITEM_COUNT;
  // a MenuState
  u8 STATE;
  // below 0 the menu has no cursor and waits for up or down
  s8 CURSOR;
  s8 PREVIOUS_CURSOR;
#ifndef __MWERKS__
  struct StartupPrompt *STARTUP;
  u8 BASE_STYLE;
#endif
} MenuWork;

PROC_VIEW(MenuProc, MenuWork)
PORT_LAYOUT(MenuWorkLayout, PORT_OFFSET(MenuProc, W.X) == 0x30 &&
  PORT_OFFSET(MenuProc, W.CURSOR_Y) == 0x3a && PORT_OFFSET(MenuProc, W.MENU) == 0x3c &&
  PORT_OFFSET(MenuProc, W.ITEM_INDICES) == 0x40 && PORT_OFFSET(MenuProc, W.ITEM_COUNT) == 0x60 &&
  PORT_OFFSET(MenuProc, W.CURSOR) == 0x62)
#ifdef __MWERKS__
PORT_LAYOUT(MenuWorkSize, sizeof(MenuWork) == 0x34)
#else
PORT_C_ENTRY MenuProc *port_menu_open(Menu8028E500 *MODEL, Proc802B0BB8 *PARENT, u8 LAYER);
// the typed menu model behind a menu pointer a native caller passes. stops with a message when the object is not one
PORT_C_ENTRY Menu8028E500 *port_menu_model(void *OBJECT);
#endif

#endif
