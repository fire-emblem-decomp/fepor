#ifndef GAME_MESSAGE_TEST_MENU_H
#define GAME_MESSAGE_TEST_MENU_H

// the debug message test menu and its three items, one class per native table (names are table addresses).
// the object is lbl_80375E44 (the list shows the message names, 24 to a page), its items are lbl_80375E38 to lbl_80375E40

#include "game/menu/menu_model.h"

#ifdef __cplusplus
class Menu8029D9A4 : public Menu8028E500 {
public:
  s16 v18() MENU_OVERRIDE;
  s16 v21() MENU_OVERRIDE;
};

// a message name row
class Item8029DAC4 : public Item8028E4B4 {
public:
  char *v4(MenuItemProc *ENT) MENU_OVERRIDE;
  void v8(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

// the page indicator
class Item8029DA78 : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item8029DA2C : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};
#endif

#ifndef __MWERKS__
PORT_C_BEGIN
extern Menu8029D9A4 lbl_80375E44;
extern Item8029DAC4 lbl_80375E38;
extern Item8029DA78 lbl_80375E3C;
extern Item8029DA2C lbl_80375E40;
void port_init_message_test_menu(void);

s32 MessageTestGetX(void);
s32 MessageTestGetWidth(void);
char *MessageTestEndText(void);
s32 MessageTestEnd(void);
char *MessageTestPageText(void);
s32 MessageTestPressPage(void);
char *MessageTestRowText(Item8029DAC4 *THIS, MenuItemProc *ITEM);
s32 MessageTestTurnPage(void);
s32 MessageTestPick(Item8029DAC4 *THIS, void *MENU, MenuItemProc *ITEM);
void MessageTestDrawRow(Item8029DAC4 *THIS, MenuProc *MENU, MenuItemProc *ITEM);
PORT_C_END
#endif

#endif
