#ifndef GAME_ORDER_MENU_ITEMS_H
#define GAME_ORDER_MENU_ITEMS_H

// the order and demand menu of the map unit commands and its five items, one class per native table (names are table addresses).
// the object is lbl_803764B8, its items are lbl_803764A4 to lbl_803764B4

#include "game/menu/menu_model.h"

#ifdef __cplusplus
class Menu8029F8E0 : public Menu802905FC {
public:
  void v2(MenuProc *CTL) MENU_OVERRIDE;
  s32 v6(MenuProc *CTL, MenuItemProc *ITEM) MENU_OVERRIDE;
  s16 v21() MENU_OVERRIDE;
  s16 v22() MENU_OVERRIDE;
  f32 v25() MENU_OVERRIDE;
};

// the first order (keep out of danger). v19 is the ArmyOrder that the shared v9 and v18 read
class Item8029F96C : public Item802905A8 {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  void v18(MenuItemProc *ENT) MENU_OVERRIDE;
  virtual u8 v19();
};

class Item8029F9C4 : public Item8029F96C {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  u8 v19() MENU_OVERRIDE;
};

class Item8029FA1C : public Item8029F96C {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  u8 v19() MENU_OVERRIDE;
};

class Item8029FA74 : public Item8029F96C {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  u8 v19() MENU_OVERRIDE;
};

class Item8029FACC : public Item8029F96C {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  u8 v19() MENU_OVERRIDE;
};
#endif

#ifndef __MWERKS__
PORT_C_BEGIN
extern Menu8029F8E0 lbl_803764B8;
extern Item8029FACC lbl_803764A4;
extern Item8029FA74 lbl_803764A8;
extern Item8029FA1C lbl_803764AC;
extern Item8029F9C4 lbl_803764B0;
extern Item8029F96C lbl_803764B4;
void port_init_order_menu(void);

void OrderMenuDraw(Menu802905FC *THIS, MenuProc *MENU);
s32 OrderMenuCancel(void);
s32 OrderMenuX(void);
s32 OrderMenuY(void);
f32 OrderMenuDepth(void);
char *OrderSafetyLabel(void);
char *OrderSafetyHelp(void);
s32 OrderSafetyId(void);
void OrderColour(Item8029F96C *THIS);
s32 OrderPick(Item8029F96C *THIS);
char *OrderMoveLabel(void);
char *OrderMoveHelp(void);
s32 OrderMoveId(void);
char *OrderNothingLabel(void);
char *OrderNothingHelp(void);
s32 OrderNothingId(void);
char *OrderEntrustLabel(void);
char *OrderEntrustHelp(void);
s32 OrderEntrustId(void);
s32 OrderEntrustState(void);
char *OrderFollowLabel(void);
char *OrderFollowHelp(void);
s32 OrderFollowId(void);
s32 OrderFollowState(void);
PORT_C_END
#endif

#endif
