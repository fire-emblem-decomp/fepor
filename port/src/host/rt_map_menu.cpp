// the methods of the menus and items in include/game/menu/item_menu_class_functions.h, one class per native table
#include "game/menu/item_menu_class_functions.h"

PORT_C_ENTRY void FullBagDraw(Menu80290490 *MODEL, MenuProc *MENU);

void Menu80290490::v2(MenuProc *MENU) {
  WeaponListDraw(this, MENU);
}

void Menu80290490::v3(MenuProc *MENU) {
  BagMenuOpened(this);
}

void Menu80290490::v4(MenuProc *MENU) {
  BagMenuClosed();
}

s32 Menu80290490::v16() {
  return BagMenuItemsX();
}

s16 Menu80290490::v17() {
  return BagMenuItemsY();
}

s16 Menu80290490::v18() {
  return BagMenuWidth();
}

s16 Menu80290490::v19() {
  return WeaponListHeight();
}

s32 Menu80290490::v20() {
  return BagMenuRowHeight();
}

s16 Menu80290490::v21() {
  return BagMenuX();
}

s16 Menu80290490::v22() {
  return BagMenuY();
}

void Menu802903B0::v2(MenuProc *MENU) {
  BagMenuDraw(this, MENU);
}

void Menu802903B0::v5(MenuProc *MENU) {
  BagMenuPlaceItems(this, MENU);
}

s16 Menu802903B0::v19() {
  return BagMenuHeight();
}

char *Item80291FC0Base::v2() {
  return nullptr;
}

void Item80291FC0Base::v8(MenuProc *MENU, MenuItemProc *ITEM) {
  BagMenuItemDraw(this, MENU, ITEM);
}

s32 Item80291FC0Base::v14(MenuProc *MENU, MenuItemProc *ITEM) {
  return BagMenuItemEnter(this, MENU, ITEM);
}

ItemSlot *Item80291FC0Base::v16(MenuItemProc *ITEM) {
  return BagMenuItemSlot(this, ITEM);
}

s32 Item80291FC0::v7(Item8028E4B4 *SELF, u8 INDEX) {
  return WeaponMenuItemState(this, SELF, INDEX);
}

s32 Item80291FC0::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return WeaponMenuItemPick(this, MENU, ITEM);
}

s32 Item80291FC0::v14(MenuProc *MENU, MenuItemProc *ITEM) {
  return WeaponMenuItemEnter(this, MENU, ITEM);
}

s32 Item80291FC0::v15(MenuProc *MENU, MenuItemProc *ITEM) {
  return WeaponMenuItemLeave();
}

s32 Item80291C40::v7(Item8028E4B4 *SELF, u8 INDEX) {
  return ItemMenuItemState(this, SELF, INDEX);
}

s32 Item80291C40::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return ItemMenuItemPick(this, process_of(MENU), ITEM);
}

void Menu80291EE0::v2(MenuProc *MENU) {
  WeaponMenuDraw(this, MENU);
}

void Menu80291588::v2(MenuProc *MENU) {
  HammerneMenuDraw(this, MENU);
}

void Menu80291588::v3(MenuProc *MENU) {
  HammerneMenuOpened(this);
}

char *Menu80291588::v30() {
  return HammerneMenuSelectSound();
}

void Menu80291668::v2(MenuProc *MENU) {
  StealMenuDraw(this, MENU);
}

void Menu80291668::v3(MenuProc *MENU) {
  StealMenuOpened(this);
}

void Menu80291368::v2(MenuProc *MENU) {
  FullBagDraw(this, MENU);
}

void Menu80291368::v3(MenuProc *MENU) {
  FullBagMenuOpened(this);
}

s32 Menu80291368::v6(MenuProc *MENU, MenuItemProc *ITEM) {
  return FullBagMenuCancel();
}

s32 Item80291E8C::v7(Item8028E4B4 *SELF, u8 INDEX) {
  return StaffMenuItemState(this, SELF, INDEX);
}

s32 Item80291E8C::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return StaffMenuItemPick(this, MENU, ITEM);
}

s32 Item80291F6C::v6() {
  return ShooterMenuItemState();
}

s32 Item80291F6C::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return ShooterMenuItemPick(this, MENU, ITEM);
}

s32 Item80291F6C::v14(MenuProc *MENU, MenuItemProc *ITEM) {
  return ShooterMenuItemEnter(this, MENU, ITEM);
}

s32 Item80291F6C::v15(MenuProc *MENU, MenuItemProc *ITEM) {
  return ShooterMenuItemLeave();
}

ItemSlot *Item80291F6C::v16(MenuItemProc *ITEM) {
  return ShooterMenuItemSlot();
}

s32 Item802916F4::v7(Item8028E4B4 *SELF, u8 INDEX) {
  return StealItemState(this, SELF, INDEX);
}

void Item802916F4::v8(MenuProc *MENU, MenuItemProc *ITEM) {
  StealItemDraw(this, MENU, ITEM);
}

s32 Item802916F4::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return StealItemPick(this, MENU, ITEM);
}

ItemSlot *Item802916F4::v16(MenuItemProc *ITEM) {
  return StealItemSlot(this, ITEM);
}

s32 Item80291614::v7(Item8028E4B4 *SELF, u8 INDEX) {
  return HammerneItemState(this, SELF, INDEX);
}

void Item80291614::v8(MenuProc *MENU, MenuItemProc *ITEM) {
  HammerneItemDraw(this, MENU, ITEM);
}

s32 Item80291614::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return HammerneItemPick(this, MENU, ITEM);
}

ItemSlot *Item80291614::v16(MenuItemProc *ITEM) {
  return HammerneItemSlot(this, ITEM);
}

char *Item802913F4::v2() {
  return nullptr;
}

s32 Item802913F4::v7(Item8028E4B4 *SELF, u8 INDEX) {
  return FullBagItemState(this, SELF, INDEX);
}

void Item802913F4::v8(MenuProc *MENU, MenuItemProc *ITEM) {
  FullBagItemDraw(this, MENU, ITEM);
}

s32 Item802913F4::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return FullBagItemPick(this, process_of(MENU), ITEM);
}

ItemSlot *Item802913F4::v16(MenuItemProc *ITEM) {
  return FullBagItemSlot(this, ITEM);
}

s32 Item802913F4::v14(MenuProc *MENU, MenuItemProc *ITEM) {
  return FullBagItemEnter();
}

char *Item802914D8::v1() {
  return SkillCommandLabel(this);
}

s32 Item802914D8::v6() {
  return ChantSkillState();
}

void Item802914D8::v8(MenuProc *MENU, MenuItemProc *ITEM) {
  SkillCommandDraw(this, MENU, ITEM);
}

s32 Item802914D8::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return SkillCommandPick(this, MENU, ITEM);
}

u8 Item802914D8::v19() {
  return ChantSkillId();
}
