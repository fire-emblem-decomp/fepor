#ifndef GAME_MENU_OPTIONS_H
#define GAME_MENU_OPTIONS_H

#ifdef __MWERKS__
#include "game/native_vtbl.h"
#define OPEN_OPTION_MENU(MODEL, PARENT) MenuOpen(&(MODEL), PARENT, 0)
#else
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#define OPEN_OPTION_MENU(MODEL, PARENT) port_menu_open(&(MODEL), PARENT, 0)

#ifdef __cplusplus
#include "game/menu/menu_model.h"

class Menu80295C7C : public Menu8028E500 {
public:
  s16 v18() override;
  f32 v25() override;
};

class Menu80295D50 : public Menu8028E500 {
public:
  f32 v25() override;
};

class Menu80295FA0 : public Menu8028E500 {
public:
  f32 v25() override;
};

class Menu8029635C : public Menu8028E500 {
public:
  f32 v25() override;
};

class Menu80296288 : public Menu8029635C {
public:
  void v3(MenuProc *CTL) override;
  void v4(MenuProc *CTL) override;
};

class OptionIndexedItem : public Item8028E4B4 {
public:
  union { s16 f4; u16 F4; };
};
#endif

PORT_C_BEGIN
#ifdef __cplusplus
extern Menu80296288 lbl_803757F0;
extern Menu8029635C lbl_803758A0;
extern Menu80295D50 lbl_80375A04;
extern Menu8029635C lbl_803757E0;
extern Menu80295FA0 lbl_80375818;
extern Menu80295FA0 lbl_8037582C;
extern Menu80295D50 lbl_80375844;
extern Menu80295C7C lbl_80375850;
extern Menu8029635C lbl_80375898;
extern Menu8029635C lbl_803758AC;
extern Menu8029635C lbl_803758B4;
extern Menu8029635C lbl_803758C4;
extern Menu8029635C lbl_803758D4;
extern Menu8029635C lbl_803758E0;
extern Menu8029635C lbl_803758F0;
extern Menu80295FA0 lbl_80375928;
extern Menu80295FA0 lbl_80375938;
extern Menu80295FA0 lbl_8037596C;
extern Menu80295D50 lbl_8037599C;
extern Menu80295D50 lbl_803759C0;
#endif
extern Menu8028E500 lbl_80375A50;
void port_open_face_menu(Proc802B0BB8 *PARENT);
PORT_C_END
#endif

#endif
