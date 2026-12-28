#ifndef GAME_SCE_VIEWER_MENU_H
#define GAME_SCE_VIEWER_MENU_H

// the debug scene viewer menu and its four items, one class per native table (names are table addresses).
// the object is SCE_MENU, its items are SCE_CYCLE_TIME_LINE to SCE_EFFECT_LINE

#include "game/menu/menu_model.h"

#ifdef __cplusplus
class Menu8029ACAC : public Menu802905FC {
public:
  void v2(MenuProc *CTL) MENU_OVERRIDE;
  s32 v20() MENU_OVERRIDE;
  s16 v21() MENU_OVERRIDE;
  s16 v22() MENU_OVERRIDE;
};

class Item8029AE34 : public Item802905A8 {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item8029ADE0 : public Item802905A8 {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item8029AD8C : public Item802905A8 {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item8029AD38 : public Item802905A8 {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};
#endif

#ifndef __MWERKS__
PORT_C_BEGIN
extern Menu8029ACAC SCE_MENU;
extern Item8029AE34 SCE_CYCLE_TIME_LINE;
extern Item8029ADE0 SCE_BACK_CONTRAST_LINE;
extern Item8029AD8C SCE_FACE_CONTRAST_LINE;
extern Item8029AD38 SCE_EFFECT_LINE;
void port_init_scene_viewer_menu(void);

void SceMenuDraw(Menu802905FC *THIS, MenuProc *MENU);
s32 SceMenuGetRowHeight(void);
s32 SceMenuGetX(void);
s32 SceMenuGetY(void);
char *SceEffectGetText(void);
const char *SceEffectGetHelp(void);
s32 SceEffectChange(void);
char *SceFaceContrastGetText(void);
const char *SceFaceContrastGetHelp(void);
s32 SceFaceContrastChange(void);
char *SceBackContrastGetText(void);
const char *SceBackContrastGetHelp(void);
s32 SceBackContrastChange(void);
char *SceCycleTimeGetText(void);
u8 *SceCycleTimeGetHelp(void);
s32 SceCycleTimeChange(void);
PORT_C_END
#endif

#endif
