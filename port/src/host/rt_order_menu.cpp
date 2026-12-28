// the order and demand menu of the map unit commands and its items, objects of the classes of their native tables
#include "m2c/m2c_prelude.h"
#include "game/menu/order_menu_items.h"

void Menu8029F8E0::v2(MenuProc *CTL) {
  OrderMenuDraw(this, CTL);
}
s32 Menu8029F8E0::v6(MenuProc *CTL, MenuItemProc *ITEM) {
  return OrderMenuCancel();
}
s16 Menu8029F8E0::v21() {
  return OrderMenuX();
}
s16 Menu8029F8E0::v22() {
  return OrderMenuY();
}
f32 Menu8029F8E0::v25() {
  return OrderMenuDepth();
}

char *Item8029F96C::v1() {
  return OrderSafetyLabel();
}
char *Item8029F96C::v2() {
  return OrderSafetyHelp();
}
s32 Item8029F96C::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return OrderPick(this);
}
void Item8029F96C::v18(MenuItemProc *ENT) {
  OrderColour(this);
}
u8 Item8029F96C::v19() {
  return OrderSafetyId();
}

char *Item8029F9C4::v1() {
  return OrderMoveLabel();
}
char *Item8029F9C4::v2() {
  return OrderMoveHelp();
}
u8 Item8029F9C4::v19() {
  return OrderMoveId();
}

char *Item8029FA1C::v1() {
  return OrderNothingLabel();
}
char *Item8029FA1C::v2() {
  return OrderNothingHelp();
}
u8 Item8029FA1C::v19() {
  return OrderNothingId();
}

char *Item8029FA74::v1() {
  return OrderEntrustLabel();
}
char *Item8029FA74::v2() {
  return OrderEntrustHelp();
}
s32 Item8029FA74::v6() {
  return OrderEntrustState();
}
u8 Item8029FA74::v19() {
  return OrderEntrustId();
}

char *Item8029FACC::v1() {
  return OrderFollowLabel();
}
char *Item8029FACC::v2() {
  return OrderFollowHelp();
}
s32 Item8029FACC::v6() {
  return OrderFollowState();
}
u8 Item8029FACC::v19() {
  return OrderFollowId();
}

PORT_C_BEGIN
Menu8029F8E0 lbl_803764B8;
Item8029FACC lbl_803764A4;
Item8029FA74 lbl_803764A8;
Item8029FA1C lbl_803764AC;
Item8029F9C4 lbl_803764B0;
Item8029F96C lbl_803764B4;
PORT_C_END

namespace {
Item8028E4B4 *const ITEMS[] = {&lbl_803764A4, &lbl_803764A8, &lbl_803764AC, &lbl_803764B0, &lbl_803764B4, nullptr};
}

void port_init_order_menu() {
  lbl_803764B8.LIST = ITEMS;
}
