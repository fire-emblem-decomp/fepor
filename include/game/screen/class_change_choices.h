#ifndef GAME_CLASS_CHANGE_CHOICES_H
#define GAME_CLASS_CHANGE_CHOICES_H

#include "game/menu/menu_model.h"
#ifdef __cplusplus

class ClassChangeChoice : public Item802905A8 {
public:
  u8 INDEX;
  char *v1() MENU_OVERRIDE;
  s32 v7(Item8028E4B4 *, u8 SOURCE) MENU_OVERRIDE;
  void v8(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  void v18(MenuItemProc *ITEM) MENU_OVERRIDE;
};

class ClassChangeChoices : public Menu80290128 {
public:
  char *v0() MENU_OVERRIDE;
  void v2(MenuProc *MENU) MENU_OVERRIDE;
  void v5(MenuProc *MENU) MENU_OVERRIDE;
  s32 v6(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  s32 v7(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  void v10(MenuProc *MENU) MENU_OVERRIDE;
};

PORT_LAYOUT(ClassChangeChoiceLayout, PORT_OFFSET(ClassChangeChoice, INDEX) == 4 && sizeof(ClassChangeChoice) == 8)
#endif
#ifndef __MWERKS__
PORT_C_BEGIN
extern ClassChangeChoices CLASS_CHANGE_MENU;
PORT_C_END
#endif
#endif
