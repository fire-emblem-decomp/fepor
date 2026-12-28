#ifndef GAME_TITLE_DEBUG_MENU_H
#define GAME_TITLE_DEBUG_MENU_H

// the debug title menu and its items, one class per native table (names are table addresses).
// the object is lbl_80375A9C, its items are lbl_80375A78 (the chapter row), lbl_80375A80 to lbl_80375A98 (the commands)

#include "game/menu/menu_model.h"

#ifdef __cplusplus
class Menu80296A50 : public Menu8028E500 {
public:
  char *v0() MENU_OVERRIDE;
  void v2(MenuProc *CTL) MENU_OVERRIDE;
  s32 v6(MenuProc *CTL, MenuItemProc *ITEM) MENU_OVERRIDE;
  s32 v7(MenuProc *CTL, MenuItemProc *ITEM) MENU_OVERRIDE;
  void v10(MenuProc *CTL) MENU_OVERRIDE;
  s16 v18() MENU_OVERRIDE;
  s16 v21() MENU_OVERRIDE;
  s16 v22() MENU_OVERRIDE;
};

// the black text row all the debug title items draw with
class Item80296D38 : public Item8028E4B4 {
public:
  void v8(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

// the chapter row, CHAPTER is the chapter number its left and right keys change
class Item80296CEC : public Item80296D38 {
public:
  s8 CHAPTER;
  char *v1() MENU_OVERRIDE;
  void v8(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80296CA0 : public Item80296D38 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80296C54 : public Item80296D38 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80296C08 : public Item80296D38 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80296BBC : public Item80296D38 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80296B70 : public Item80296D38 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80296AD8 : public Item80296D38 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};
#endif

#ifndef __MWERKS__
PORT_C_BEGIN
extern Menu80296A50 lbl_80375A9C;
extern Item80296CEC lbl_80375A78;
extern Item80296CA0 lbl_80375A80;
extern Item80296C54 lbl_80375A84;
extern Item80296C08 lbl_80375A88;
extern Item80296BBC lbl_80375A8C;
extern Item80296B70 lbl_80375A90;
extern Item80296AD8 lbl_80375A98;
void port_init_debug_title_menu(void);
void DebugTitleMenuOpen(Proc802B0BB8 *PARENT);

char *DebugTitleMenuTitle(void);
void DebugTitleMenuDraw(Menu80296A50 *SELF, MenuProc *MENU);
s32 DebugTitleMenuCancel(void);
s32 DebugTitleMenuNextRank(void);
void DebugTitleMenuDrawCursor(Menu80296A50 *SELF, MenuProc *MENU);
s32 DebugTitleMenuGetWidth(void);
s32 DebugTitleMenuGetX(void);
s32 DebugTitleMenuGetY(void);
void DebugTitleRowDraw(Item80296D38 *SELF, MenuProc *MENU, MenuItemProc *ITEM);
char *DebugTitleChapterLabel(void);
void DebugTitleChapterDraw(Item80296CEC *SELF, MenuProc *MENU, MenuItemProc *ITEM);
s32 DebugTitleChapterPick(Item80296CEC *SELF);
s32 DebugTitleChapterChange(Item80296CEC *SELF);
char *DebugTitleFileMenuLabel(void);
s32 DebugTitleFileMenuPick(void);
char *DebugTitleProductionLabel(void);
s32 DebugTitleProductionPick(void);
char *DebugTitlePreviewerLabel(void);
s32 DebugTitlePreviewerPick(void);
char *DebugTitleExportLabel(void);
s32 DebugTitleExportPick(void);
char *DebugTitleImportLabel(void);
s32 DebugTitleImportPick(void);
char *DebugTitleShiftCardLabel(void);
s32 DebugTitleShiftCardPick(void);
PORT_C_END
#endif

#endif
