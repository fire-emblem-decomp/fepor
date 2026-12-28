// the command menu of the map and its items, objects of the classes of their native tables
#include "m2c/m2c_prelude.h"
#include "game/menu/menu_model.h"
#include "game/menu/item_menu_class_functions.h"
#include "game/proto/menu_providers.h"

char *Menu80291748::v0() {
  return InterruptAskText();
}

char *Menu802917D4::v0() {
  return ReinforceAskText();
}

s32 Menu802917D4::v6(MenuProc *CTL, MenuItemProc *ITEM) {
  return ReinforceAskCancel();
}

char *Menu80291860::v0() {
  return EscapeAskText();
}

s32 Menu80291860::v6(MenuProc *CTL, MenuItemProc *ITEM) {
  return EscapeAskCancel();
}

char *Menu80291860::v33() {
  return EscapeAskSecondLine();
}

char *Menu802918F0::v0() {
  return ArriveAskText();
}

s32 Menu802918F0::v6(MenuProc *CTL, MenuItemProc *ITEM) {
  return ArriveAskCancel();
}

char *Menu802918F0::v33() {
  return ArriveAskSecondLine();
}

char *Menu80291448::v0() {
  return FullBagAskText();
}

s32 Menu80291448::v6(MenuProc *CTL, MenuItemProc *ITEM) {
  return FullBagAskCancel();
}

char *Menu80291448::v33() {
  return FullBagAskSecondLine();
}

PORT_C_BEGIN
Menu80292014 lbl_803756DC;
Menu80290490 lbl_8031C600;
Menu802903B0 lbl_8031C630;
Item80291FC0 lbl_803756E4;
Item80291C40 lbl_8037570C;
Menu80291EE0 lbl_8031C610;
Menu80290490 lbl_8031C620;
Menu80291668 lbl_8031C688;
Menu80291588 lbl_8031C698;
Menu80291368 lbl_8031C6C0;
Item80291F6C lbl_803756E8;
Item80291E8C lbl_803756EC;
Item802916F4 lbl_80375724;
Item80291614 lbl_80375728;
Item802914D8 lbl_8037572C;
Item802913F4 lbl_8037573C;
Menu802905FC lbl_80375704;
Menu80291B0C lbl_8031C640;
Menu80291980 lbl_8031C64C;
Menu802918F0 lbl_8031C658;
Menu80291860 lbl_8031C664;
Menu802917D4 lbl_8031C670;
Menu80291748 lbl_8031C67C;
Menu80291448 lbl_8031C6B4;
Item80291BEC lbl_80375710;
Item80291B98 lbl_80375714;
Item80291AB8 lbl_80375718;
Item80291A64 lbl_8037571C;
Item80291A10 lbl_80375720;
Item80291E38 lbl_803756F0;
Item80291DE4 lbl_803756F4;
Item80291D90 lbl_803756F8;
Item80291D3C lbl_803756FC;
Item80291CE8 lbl_80375700;
Item80292A90 lbl_80375660;
Item80292A3C lbl_80375664;
Item802929E8 lbl_80375668;
Item80292994 lbl_8037566C;
Item80292940 lbl_80375670;
Item802928EC lbl_80375674;
Item80292898 lbl_80375678;
Item80292844 lbl_8037567C;
Item802927F0 lbl_80375680;
Item8029279C lbl_80375684;
Item80292748 lbl_80375688;
Item802926F4 lbl_8037568C;
Item802926A0 lbl_80375690;
Item8029264C lbl_80375694;
Item802925F8 lbl_80375698;
Item802925A4 lbl_8037569C;
Item80292550 lbl_803756A0;
Item802924F0 lbl_803756A4;
Item80292490 lbl_803756A8;
Item8029243C lbl_803756AC;
Item802923E8 lbl_803756B0;
Item80292394 lbl_803756B4;
Item80292340 lbl_803756B8;
Item802922EC lbl_803756BC;
Item80292298 lbl_803756C0;
Item80292244 lbl_803756C4;
Item802921F0 lbl_803756C8;
Item8029219C lbl_803756CC;
Item80292148 lbl_803756D0;
Item802920F4 lbl_803756D4;
Item802920A0 lbl_803756D8;
PORT_C_END

namespace {
// the item list of the command menu in native order
Item8028E4B4 *WEAPON_ITEMS[] = {&lbl_803756E4, &lbl_803756E4, &lbl_803756E4, &lbl_803756E4, nullptr};
Item8028E4B4 *INVENTORY_ITEMS[] = {
  &lbl_8037570C, &lbl_8037570C, &lbl_8037570C, &lbl_8037570C,
  &lbl_8037570C, &lbl_8037570C, &lbl_8037570C, &lbl_8037570C, nullptr
};
Item8028E4B4 *const ITEMS_8029124C[] = {
  &lbl_803756EC, &lbl_803756EC, &lbl_803756EC, &lbl_803756EC, nullptr
};
Item8028E4B4 *const ITEMS_80375098[] = {&lbl_803756E8, nullptr};
Item8028E4B4 *const ITEMS_802912D8[] = {
  &lbl_80375724, &lbl_80375724, &lbl_80375724, &lbl_80375724,
  &lbl_80375724, &lbl_80375724, &lbl_80375724, &lbl_80375724, nullptr
};
Item8028E4B4 *const ITEMS_802912FC[] = {
  &lbl_80375728, &lbl_80375728, &lbl_80375728, &lbl_80375728, nullptr
};
Item8028E4B4 *const ITEMS_80291310[] = {
  &lbl_8037573C, &lbl_8037573C, &lbl_8037573C, &lbl_8037573C, &lbl_8037573C, nullptr
};
Item8028E4B4 *OPTION_ITEMS[] = {&lbl_803756F0, &lbl_803756F4, &lbl_803756F8, &lbl_803756FC, &lbl_80375700, nullptr};
Item8028E4B4 *CONFIRM_ITEMS[] = {&lbl_80375710, &lbl_80375714, nullptr};
Item8028E4B4 *SEIZE_ITEMS[] = {&lbl_80375718, &lbl_8037571C, nullptr};
Item8028E4B4 *EQUIPMENT_CONFIRM_ITEMS[] = {&lbl_80375718, &lbl_80375720, nullptr};
Item8028E4B4 *COMMAND_ITEMS[] = {&lbl_80375664, &lbl_80375668, &lbl_803756AC, &lbl_8037566C, &lbl_80375674, &lbl_8037567C, &lbl_80375694, &lbl_80375680, &lbl_803756B0, &lbl_803756C4, &lbl_80375684, &lbl_80375688, &lbl_8037568C, &lbl_80375690, &lbl_80375698, &lbl_8037569C, &lbl_803756B4, &lbl_803756A0, &lbl_803756A8, &lbl_803756A4, &lbl_80375678, &lbl_803756D0, &lbl_803756D4, &lbl_80375670, &lbl_803756C0, &lbl_803756D8, &lbl_803756B8, &lbl_803756BC, &lbl_80375660, nullptr};
}

void port_map_command_menu_init(void) {
  lbl_803756DC.LIST = COMMAND_ITEMS;
  lbl_8031C600.LIST = WEAPON_ITEMS;
  lbl_8031C630.LIST = INVENTORY_ITEMS;
  lbl_8031C610.LIST = ITEMS_80375098;
  lbl_8031C620.LIST = ITEMS_8029124C;
  lbl_8031C688.LIST = ITEMS_802912D8;
  lbl_8031C698.LIST = ITEMS_802912FC;
  lbl_8031C6C0.LIST = ITEMS_80291310;
  lbl_80375704.LIST = OPTION_ITEMS;
  lbl_8031C640.LIST = CONFIRM_ITEMS;
  lbl_8031C64C.LIST = SEIZE_ITEMS;
  lbl_8031C658.LIST = SEIZE_ITEMS;
  lbl_8031C664.LIST = SEIZE_ITEMS;
  lbl_8031C670.LIST = SEIZE_ITEMS;
  lbl_8031C67C.LIST = SEIZE_ITEMS;
  lbl_8031C6B4.LIST = EQUIPMENT_CONFIRM_ITEMS;
}

namespace {
class Item80298DF0 : public Item802905A8 {
public:
  char *v1() override { return const_cast<char *>(DebugStringPlainLabel()); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return DebugStringPlainPick(); }
};

class Item80298D9C : public Item802905A8 {
public:
  char *v1() override { return const_cast<char *>(DebugStringWideLabel()); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return DebugStringWidePick(); }
};

class Item80298D48 : public Item802905A8 {
public:
  char *v1() override { return const_cast<char *>(DebugStringNarrowLabel()); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return DebugStringNarrowPick(); }
};

class Item80299058 : public Item8028E4B4 {
public:
  char *v1() override { return const_cast<char *>(DebugFillStorageLabel()); }
  s32 v6() override { return DebugFillStorageState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return DebugFillStoragePick(); }
};

class Item8029900C : public Item8028E4B4 {
public:
  char *v1() override { return const_cast<char *>(DebugKeyboardLabel()); }
  s32 v6() override { return DebugKeyboardState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return DebugKeyboardPick(); }
};

class Item80298FC0 : public Item8028E4B4 {
public:
  char *v1() override { return const_cast<char *>(DebugBaseLabel()); }
  s32 v6() override { return DebugBaseState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return DebugBasePick(); }
};

class Item80298F74 : public Item8028E4B4 {
public:
  char *v1() override { return const_cast<char *>(DebugResumeBaseLabel()); }
  s32 v6() override { return DebugResumeBaseState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return DebugResumeBasePick(); }
};

class Item80298F28 : public Item8028E4B4 {
public:
  char *v1() override { return const_cast<char *>(DebugPreBaseLabel()); }
  s32 v6() override { return DebugPreBaseState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return DebugPreBasePick(); }
};

class Item80298EDC : public Item8028E4B4 {
public:
  char *v1() override { return const_cast<char *>(DebugMarchLabel()); }
  s32 v6() override { return DebugMarchState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return DebugMarchPick(); }
};

class Item80298E90 : public Item8028E4B4 {
public:
  char *v1() override { return const_cast<char *>(DebugReinforcementLabel()); }
  s32 v6() override { return DebugReinforcementState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return DebugReinforcementPick(); }
};

class Item80298C28 : public Item8028E4B4 {
public:
  char *v1() override { return const_cast<char *>(DebugUnlockTutorialsLabel()); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return DebugUnlockTutorialsPick(); }
};

class Menu80298BA0 : public Menu8028E500 {
};

class Menu80298CC0 : public Menu8028E500 {
public:
  s32 v16() override { return DebugStringTestMenuItemX(); }
  s16 v18() override { return DebugStringTestMenuWidth(); }
  s32 v20() override { return DebugStringTestMenuRowHeight(); }
  s16 v21() override { return DebugStringTestMenuX(); }
  s16 v22() override { return DebugStringTestMenuY(); }
};

}

PORT_C_BEGIN
Item80298DF0 lbl_80375C10;
Item80298D9C lbl_80375C18;
Item80298D48 lbl_80375C20;
Item80299058 lbl_80375C30;
Item8029900C lbl_80375C34;
Item80298FC0 lbl_80375C38;
Item80298F74 lbl_80375C3C;
Item80298F28 lbl_80375C40;
Item80298EDC lbl_80375C44;
Item80298E90 lbl_80375C48;
Item80298C28 lbl_80375C54;
Menu80298BA0 lbl_80375C5C;
Menu80298CC0 lbl_80375C28;
PORT_C_END

namespace {
Item8028E4B4 *const ITEMS_80298B2C[] = {
  &lbl_80375C30, &lbl_80375C34, &lbl_80375C38, &lbl_80375C40, &lbl_80375C44, &lbl_80375C48, &lbl_80375C54, nullptr
};
Item8028E4B4 *const ITEMS_80298A88[] = {
  &lbl_80375C10, &lbl_80375C18, &lbl_80375C20, nullptr
};
}

void port_open_80375C5C(Proc802B0BB8 *PARENT) {
  lbl_80375C5C.LIST = ITEMS_80298B2C;
  port_menu_open(&lbl_80375C5C, PARENT, 0);
}

void port_open_80375C28(Proc802B0BB8 *PARENT) {
  lbl_80375C28.LIST = ITEMS_80298A88;
  port_menu_open(&lbl_80375C28, PARENT, 0);
}
