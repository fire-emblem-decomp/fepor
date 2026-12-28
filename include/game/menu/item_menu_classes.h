// the map menu and item classes: data members and virtual slots, the host bodies are in the units. mwcc reads this too, in a
// c++ block before any c mention of the tags (item_menu_classes_cxx.h)
#ifndef GAME_ITEM_MENU_CLASSES_H
#define GAME_ITEM_MENU_CLASSES_H

#include "game/menu/menu_model.h"
#include "game/unit/unit_record.h"

#ifdef __cplusplus
// the weapons of a unit, with its portrait above and the forecast of its values on the right
class Menu80290490 : public Menu802905FC {
public:
  struct ResFixHdr *TEXTURES;
  Unit802BB9C4 *UNIT;
  void v2(MenuProc *MENU) MENU_OVERRIDE;
  void v3(MenuProc *MENU) MENU_OVERRIDE;
  void v4(MenuProc *MENU) MENU_OVERRIDE;
  s32 v16() MENU_OVERRIDE;
  s16 v17() MENU_OVERRIDE;
  s16 v18() MENU_OVERRIDE;
  s16 v19() MENU_OVERRIDE;
  s32 v20() MENU_OVERRIDE;
  s16 v21() MENU_OVERRIDE;
  s16 v22() MENU_OVERRIDE;
};

// the whole bag of a unit: weapons and staves first, the other items below a gap
class Menu802903B0 : public Menu80290490 {
public:
  void v2(MenuProc *MENU) MENU_OVERRIDE;
  void v5(MenuProc *MENU) MENU_OVERRIDE;
  s16 v19() MENU_OVERRIDE;
};

class Item80291FC0Base : public Item802905A8 {
public:
  char *v2() MENU_OVERRIDE;
  void v8(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  s32 v14(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  ItemSlot *v16(MenuItemProc *ITEM) MENU_OVERRIDE;
};

class Item80291FC0 : public Item80291FC0Base {
public:
  s32 v7(Item8028E4B4 *SELF, u8 INDEX) MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  s32 v14(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  s32 v15(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};

class Item80291C40 : public Item80291FC0Base {
public:
  s32 v7(Item8028E4B4 *SELF, u8 INDEX) MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};

class Menu80291EE0 : public Menu80290490 {
public:
  void v2(MenuProc *MENU) MENU_OVERRIDE;
};

class Menu80291588 : public Menu80290490 {
public:
  void v2(MenuProc *MENU) MENU_OVERRIDE;
  void v3(MenuProc *MENU) MENU_OVERRIDE;
  char *v30() MENU_OVERRIDE;
};

class Menu80291668 : public Menu802903B0 {
public:
  void v2(MenuProc *MENU) MENU_OVERRIDE;
  void v3(MenuProc *MENU) MENU_OVERRIDE;
};

class Menu80291368 : public Menu80290490 {
public:
  void v2(MenuProc *MENU) MENU_OVERRIDE;
  void v3(MenuProc *MENU) MENU_OVERRIDE;
  s32 v6(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};

class Item80291E8C : public Item80291FC0Base {
public:
  s32 v7(Item8028E4B4 *SELF, u8 INDEX) MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};

class Item80291F6C : public Item80291FC0Base {
public:
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  s32 v14(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  s32 v15(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  ItemSlot *v16(MenuItemProc *ITEM) MENU_OVERRIDE;
};

class Item802916F4 : public Item80291FC0Base {
public:
  s32 v7(Item8028E4B4 *SELF, u8 INDEX) MENU_OVERRIDE;
  void v8(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  ItemSlot *v16(MenuItemProc *ITEM) MENU_OVERRIDE;
};

class Item80291614 : public Item80291FC0Base {
public:
  s32 v7(Item8028E4B4 *SELF, u8 INDEX) MENU_OVERRIDE;
  void v8(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  ItemSlot *v16(MenuItemProc *ITEM) MENU_OVERRIDE;
};

class Item802913F4 : public Item802905A8 {
public:
  char *v2() MENU_OVERRIDE;
  s32 v7(Item8028E4B4 *SELF, u8 INDEX) MENU_OVERRIDE;
  void v8(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  ItemSlot *v16(MenuItemProc *ITEM) MENU_OVERRIDE;
  s32 v14(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};

class Item802914D8 : public Item80291FC0Base {
public:
  char *v1() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  void v8(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  virtual u8 v19();  // its skill
};

class Menu80291748 : public Menu80290324 {
public:
  char *v0() MENU_OVERRIDE;
};

class Menu802917D4 : public Menu80290324 {
public:
  char *v0() MENU_OVERRIDE;
  s32 v6(MenuProc *CTL, MenuItemProc *ITEM) MENU_OVERRIDE;
};

class Menu80291860 : public Menu80290294 {
public:
  char *v0() MENU_OVERRIDE;
  s32 v6(MenuProc *CTL, MenuItemProc *ITEM) MENU_OVERRIDE;
  char *v33() MENU_OVERRIDE;
};

class Menu802918F0 : public Menu80290294 {
public:
  char *v0() MENU_OVERRIDE;
  s32 v6(MenuProc *CTL, MenuItemProc *ITEM) MENU_OVERRIDE;
  char *v33() MENU_OVERRIDE;
};

class Menu80291448 : public Menu80290294 {
public:
  char *v0() MENU_OVERRIDE;
  s32 v6(MenuProc *CTL, MenuItemProc *ITEM) MENU_OVERRIDE;
  char *v33() MENU_OVERRIDE;
};

#endif
#endif
