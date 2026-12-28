#ifndef GAME_BASES_MENU_PORT_H
#define GAME_BASES_MENU_PORT_H

#ifndef __MWERKS__
#include "game/menu/menu_prompts.h"
#include "game/bases/menu_items_bases.h"

#ifdef __cplusplus
PORT_CPP_BEGIN
class Item8029BF54 : public Item8029C0EC {
public:
  void v8(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  void v17(MenuProc *MENU) MENU_OVERRIDE;
  virtual bool highlighted() { return false; }
};

class Item8029E4F4 : public Item8029BF54 {
public:
  u8 AVAILABLE;
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  bool highlighted() MENU_OVERRIDE { return AVAILABLE != 0; }
};
PORT_LAYOUT(BasesConversationAvailable, PORT_OFFSET(Item8029E4F4, AVAILABLE) == 4)

class Menu8029E310 : public Menu8029C13C {
public:
  Menu8029E310();
  void v2(MenuProc *MENU) MENU_OVERRIDE;
  s32 v6(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  void v10(MenuProc *) MENU_OVERRIDE {}
  u8 v14(MenuProc *MENU) MENU_OVERRIDE;
  void v33(MenuProc *MENU) MENU_OVERRIDE;
};

class Menu8029E1CC : public Menu8029C13C {
public:
  Menu8029E1CC();
  void v3(MenuProc *MENU) MENU_OVERRIDE;
  void v4(MenuProc *MENU) MENU_OVERRIDE;
};
PORT_CPP_END

PORT_C_BEGIN
extern Item8028E4B4 *lbl_8029DE84[3];
extern Item8028E4B4 *lbl_8029DE90[7];
MenuProc *port_open_bases_main(Menu8029C13C *MODEL, Proc802B0BB8 *PARENT);
PORT_C_END
#endif
#else
typedef struct Item8029E4F4 {
  void *VT;
  u8 AVAILABLE;
} Item8029E4F4;
PORT_LAYOUT(BasesConversationAvailable, PORT_OFFSET(Item8029E4F4, AVAILABLE) == 4)
#endif
#endif
