// the functions of src/game/bases that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// the second part needs c++ mode, include this again after #pragma cplusplus on to get it
#ifndef INCLUDE_GAME_PROTO_BASES_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_BASES_FUNCTIONS_H
#include "m2c/port.h"
#include "game/bases/bag_menu.h"
#include "game/bases/item_grid_record.h"
#include "game/bases/roster_convoy_view.h"
#include "game/bases/shop_gold_window.h"
#include "game/gxcolor.h"
#include "game/item/item_slot.h"
#include "game/list_link.h"
#include "game/menu/win_bounds.h"
#include "game/menu/window_record.h"
#include "game/rect16.h"
#ifdef __cplusplus
extern "C" {
#endif
struct BasesStringEditorProc;
void ListInit(void *OBJECT);
void ListSpliceAll(LinkList *LIST, Link **BEFORE, LinkList *OTHER, void *OTHER_FIRST, void *UP_TO);
void GXColorSet(GXColor *COLOR, u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA);
void Rect16Set(Rect16 *RECT, s16 X0, s16 Y0, s16 X1, s16 Y1);
ItemSlot *BagSlot(void *BAG, s32 SLOT);
void BagCloseGaps(void *WINDOW);
ItemSlot *BagSelected(void *WINDOW);
s16 BagEmptyItemSlot(void *WINDOW);
s16 BagEmptyWeaponSlot(void *WINDOW);
s16 BagEmptySlot(ItemMenu80164998 *BAG);
s16 BagSlotBelow(ItemMenu80164998 *BAG, s16 START);
s16 BagSlotAbove(ItemMenu80164998 *BAG, s16 START);
void *BagDestroy(void *OBJECT, s32 DELETES);
void LabelSetMessage(sptr WINDOW, sptr KEY);
#ifdef __MWERKS__
Rec8016A580 *RosterConvoyConstruct(Rec8016A580 *WINDOW, s32 X, s32 Y, s32 HEIGHT, s32 LAYER);
#endif
void MapPictureFreeCurrent(void);
void *BaseSkillListDelete(Win8029C298 *WINDOW, s16 FREE);
void BaseSkillListLayOut(WinBounds *WINDOW);
s32 SupportTalkIsDue(void);
void PartnerListLayOut(WinBounds *WINDOW);
s32 UnitHasSupports(void *UNIT);
void ListSplice(LinkList *LIST, Link **PLACE, LinkList *OTHER);
s32 ShopGoldWindowCount(const Rec80191F14 *WINDOW);
void LinkListInit(void *OBJECT);
#ifdef __MWERKS__
Win8017B60C *SecondhandGridConstruct(Win8017B60C *GRID, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
#endif
void InfoEntriesInit(void *OBJECT);
s32 KeyboardWinKeyWidth(void);
s32 KeyboardWinKeyHeight(void);
char *KeyboardKeyAt(s32 KEY_SET, s16 COLUMN, s16 ROW);
s32 KeyboardColumns(s32 KEY_SET);
s32 KeyboardRows(s32 KEY_SET);
struct BasesStringEditorProc *TextEditorOpen(char *TEXT, const char *DEFAULT, void *PARENT);
struct BasesStringEditorProc *TextEditorOpenWithIcon(char *TEXT, const char *DEFAULT, s32 ICON, void *PARENT);
#ifdef __cplusplus
}
#endif
#endif

#if defined(__cplusplus) && !defined(INCLUDE_GAME_PROTO_BASES_FUNCTIONS_H_CPP)
#define INCLUDE_GAME_PROTO_BASES_FUNCTIONS_H_CPP
#include "game/vslots.h"
extern "C" {
struct Ctor801C41B4;
#ifdef __MWERKS__
VSlots9 *SupportUnitListConstruct(VSlots9 *WINDOW, s32 X, s32 Y, s32 HEIGHT, s32 LAYER);
#endif
extern "C" void InfoListLayOut(Ctor801C41B4 *WINDOW);
}
#endif
