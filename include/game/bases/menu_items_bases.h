// the bases menu item classes whose members the map and bases code read: data members and virtual slots, the bodies are in
// the units. mwcc reads this in a c++ block before any c mention of the tags (menu_model_cxx.h first)
#ifndef GAME_MENU_ITEMS_BASES_H
#define GAME_MENU_ITEMS_BASES_H

#include "game/menu/menu_model.h"

#ifdef __cplusplus
class Item8029C0EC : public Item8028E4B4 {
public:
  void v8(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  virtual void v17(MenuProc *MENU);
};

class Item8029F26C : public Item8029C0EC {
public:
  void v8(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};

// the reason the item is not available, read through the item pointer at offset 4
class Item8029F12C : public Item8029F26C {
public:
#ifdef __MWERKS__
  s8 REASON;
#else
  s8 REASON = 0;
#endif
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};
PORT_LAYOUT(Item8029F12CReason, PORT_OFFSET(Item8029F12C, REASON) == 4)

class Item8029F488 : public Item8029C0EC {
public:
  void v8(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  void v17(MenuProc *MENU) MENU_OVERRIDE;
};

class Item8029F438 : public Item8029F488 {
public:
#ifdef __MWERKS__
  s8 REASON;
#else
  s8 REASON = 0;
#endif
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};
PORT_LAYOUT(Item8029F438Reason, PORT_OFFSET(Item8029F438, REASON) == 4)
#endif

#endif
