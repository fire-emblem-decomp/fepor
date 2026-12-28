#ifndef GAME_FACE_TEST_MENU_H
#define GAME_FACE_TEST_MENU_H

// the debug face test menu and its nine items, one class per native table (names are table addresses).
// the object is lbl_80375778, its items are lbl_80375754 to lbl_80375774

#include "game/menu/menu_model.h"

#ifdef __cplusplus
class Menu80292D4C : public Menu8028E500 {
public:
  s32 v6(MenuProc *CTL, MenuItemProc *ITEM) MENU_OVERRIDE;
};

// the face name row
class Item80292D00 : public Item8028E4B4 {
public:
  void v8(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v13(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292FE8 : public Item8028E4B4 {
public:
  void v8(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292F9C : public Item8028E4B4 {
public:
  void v8(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292F50 : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292F04 : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292EB8 : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292E6C : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292E20 : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292DD4 : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};
#endif

#ifndef __MWERKS__
PORT_C_BEGIN
extern Menu80292D4C lbl_80375778;
extern Item80292D00 lbl_80375754;
extern Item80292FE8 lbl_80375758;
extern Item80292F9C lbl_8037575C;
extern Item80292F50 lbl_80375760;
extern Item80292F04 lbl_80375764;
extern Item80292EB8 lbl_80375768;
extern Item80292E6C lbl_8037576C;
extern Item80292E20 lbl_80375770;
extern Item80292DD4 lbl_80375774;
void port_init_face_test_menu(void);

s32 FaceTestMenuCancel(void);
void FaceTestFaceDraw(Item80292D00 *THIS, MenuProc *MENU, MenuItemProc *ITEM);
s32 FaceTestFacePick(void);
s32 FaceTestFaceInput(Item80292D00 *THIS, Proc802B0BB8 *MENU);
void FaceTestMouthDraw(Item80292FE8 *THIS, MenuProc *MENU, MenuItemProc *ITEM);
s32 FaceTestMouthPick(void);
void FaceTestMouthPositionDraw(Item80292F9C *THIS, MenuProc *MENU, MenuItemProc *ITEM);
s32 FaceTestMouthPositionPick(void);
char *FaceTestBlinkLabel(void);
s32 FaceTestBlinkPick(void);
char *FaceTestEyesOpenLabel(void);
s32 FaceTestEyesOpenPick(void);
char *FaceTestEyesHalfOpenLabel(void);
s32 FaceTestEyesHalfOpenPick(void);
char *FaceTestEyesClosedLabel(void);
s32 FaceTestEyesClosedPick(void);
char *FaceTestWinkLeftLabel(void);
s32 FaceTestWinkLeftPick(void);
char *FaceTestWinkRightLabel(void);
s32 FaceTestWinkRightPick(void);
PORT_C_END
#endif

#endif
