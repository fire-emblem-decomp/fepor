#ifndef GAME_ITEM_MENU_CLASS_FUNCTIONS_H
#define GAME_ITEM_MENU_CLASS_FUNCTIONS_H

#include "game/menu/item_menu_classes.h"

#ifdef __cplusplus
extern "C" {

void BagMenuDraw(Menu80290490 *MODEL, MenuProc *MENU);
void BagMenuPlaceItems(Menu802903B0 *MODEL, MenuProc *MENU);
ItemSlot *BagMenuItemSlot(Item80291FC0Base *MODEL, MenuItemProc *ITEM);
void BagMenuItemDraw(Item80291FC0Base *MODEL, MenuProc *MENU, MenuItemProc *ITEM);
void WeaponListDraw(Menu80290490 *MODEL, MenuProc *MENU);
void BagMenuClosed(void);
s32 BagMenuItemEnter(Item80291FC0Base *MODEL, MenuProc *MENU, MenuItemProc *ITEM);
void BagMenuOpened(Menu80290490 *MODEL);
s32 ItemMenuItemPick(struct Item80291C40 *OBJECT, Proc802B0BB8 *MENU, MenuItemProc *ITEM);
s32 ItemMenuItemState(struct Item80291C40 *OBJECT, void *SELF, s32 INDEX);
s32 WeaponMenuItemState(struct Item80291FC0 *OBJECT, void *SELF, s32 INDEX);
s32 WeaponMenuItemPick(Item80291FC0 *MODEL, MenuProc *MENU, MenuItemProc *ITEM);
s32 WeaponMenuItemEnter(Item80291FC0Base *MODEL, MenuProc *MENU, MenuItemProc *ITEM);
s32 WeaponMenuItemLeave(void);
s32 BagMenuWidth(void);
s32 BagMenuHeight(void);
s32 BagMenuItemsX(void);
s32 BagMenuItemsY(void);
s32 BagMenuRowHeight(void);
s32 BagMenuX(void);
s32 BagMenuY(void);
s32 WeaponListHeight(void);

extern Menu80291EE0 lbl_8031C610;
extern Menu80290490 lbl_8031C620;
extern Menu80291668 lbl_8031C688;
extern Menu80291588 lbl_8031C698;
extern Menu80291368 lbl_8031C6C0;

void BagMenuDrawValues(Menu80290490 *MODEL, struct Battle8033AEAC *BATTLE, f32 X, f32 Y);
void FullBagMenuOpened(Menu80290490 *MODEL);
s32 FullBagMenuCancel(void);
void HammerneMenuOpened(Menu80290490 *MODEL);
void StealMenuOpened(Menu80290490 *MODEL);
void WeaponMenuDraw(Menu80290490 *MODEL, MenuProc *MENU);
void HammerneMenuDraw(Menu80290490 *MODEL, MenuProc *MENU);
char *HammerneMenuSelectSound(void);
void StealMenuDraw(Menu80290490 *MODEL, MenuProc *MENU);
s32 StaffMenuItemState(struct Item80291E8C *MODEL, void *SELF, s32 INDEX);
s32 StaffMenuItemPick(Item80291E8C *MODEL, MenuProc *MENU, MenuItemProc *ITEM);
s32 ShooterMenuItemState(void);
s32 ShooterMenuItemPick(Item80291F6C *MODEL, MenuProc *MENU, MenuItemProc *ITEM);
s32 ShooterMenuItemEnter(Item80291FC0Base *MODEL, MenuProc *MENU, MenuItemProc *ITEM);
s32 ShooterMenuItemLeave(void);
ItemSlot *ShooterMenuItemSlot(void);
s32 StealItemState(struct Item802916F4 *MODEL, void *SELF, s32 INDEX);
void StealItemDraw(Item802905A8 *MODEL, MenuProc *MENU, MenuItemProc *ITEM);
s32 StealItemPick(Item802916F4 *MODEL, MenuProc *MENU, MenuItemProc *ITEM);
ItemSlot *StealItemSlot(Item802916F4 *MODEL, MenuItemProc *ITEM);
s32 HammerneItemState(struct Item80291614 *MODEL, void *SELF, s32 INDEX);
void HammerneItemDraw(Item802905A8 *MODEL, MenuProc *MENU, MenuItemProc *ITEM);
s32 HammerneItemPick(Item80291614 *MODEL, MenuProc *MENU, MenuItemProc *ITEM);
ItemSlot *HammerneItemSlot(Item80291614 *MODEL, MenuItemProc *ITEM);
s32 FullBagItemState(struct Item802913F4 *MODEL, void *SELF, u8 INDEX);
void FullBagItemDraw(Item802905A8 *MODEL, MenuProc *MENU, MenuItemProc *ITEM);
s32 FullBagItemPick(Item802905A8 *MODEL, Proc802B0BB8 *MENU, MenuItemProc *ITEM);
ItemSlot *FullBagItemSlot(Item802913F4 *MODEL, MenuItemProc *ITEM);
s32 FullBagItemEnter(void);
char *SkillCommandLabel(Item802914D8 *MODEL);
s32 ChantSkillState(void);
void SkillCommandDraw(Item802905A8 *MODEL, MenuProc *MENU, MenuItemProc *ITEM);
s32 SkillCommandPick(Item802914D8 *MODEL, MenuProc *MENU, MenuItemProc *ITEM);
s32 ChantSkillId(void);
extern Menu802918F0 lbl_8031C658;
extern Menu80291860 lbl_8031C664;
extern Menu802917D4 lbl_8031C670;
extern Menu80291748 lbl_8031C67C;
extern Menu80291448 lbl_8031C6B4;
}
#endif

PORT_C_BEGIN
void port_map_command_menu_init(void);
void port_open_80375C5C(Proc802B0BB8 *PARENT);
void port_open_80375C28(Proc802B0BB8 *PARENT);
void UnitsLoadModels(void);
const char *DebugStringPlainLabel(void);
s32 DebugStringPlainPick(void);
const char *DebugStringWideLabel(void);
s32 DebugStringWidePick(void);
const char *DebugStringNarrowLabel(void);
s32 DebugStringNarrowPick(void);
const char *DebugFillStorageLabel(void);
s32 DebugFillStorageState(void);
s32 DebugFillStoragePick(void);
const char *DebugKeyboardLabel(void);
s32 DebugKeyboardState(void);
s32 DebugKeyboardPick(void);
const char *DebugBaseLabel(void);
s32 DebugBaseState(void);
s32 DebugBasePick(void);
const char *DebugResumeBaseLabel(void);
s32 DebugResumeBaseState(void);
s32 DebugResumeBasePick(void);
const char *DebugPreBaseLabel(void);
s32 DebugPreBaseState(void);
s32 DebugPreBasePick(void);
const char *DebugMarchLabel(void);
s32 DebugMarchState(void);
s32 DebugMarchPick(void);
const char *DebugReinforcementLabel(void);
s32 DebugReinforcementState(void);
s32 DebugReinforcementPick(void);
const char *DebugUnlockTutorialsLabel(void);
s32 DebugUnlockTutorialsPick(void);
s32 DebugStringTestMenuItemX(void);
s32 DebugStringTestMenuWidth(void);
s32 DebugStringTestMenuRowHeight(void);
s32 DebugStringTestMenuX(void);
s32 DebugStringTestMenuY(void);
PORT_C_END

#endif
