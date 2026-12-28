#ifndef GAME_MENU_BASE_SLOTS_H
#define GAME_MENU_BASE_SLOTS_H

#include "game/menu/menu_work.h"
#include "game/item/item_slot.h"

struct VSlots7;

#ifdef __cplusplus
class Item8028E4B4;
class Menu8028E500;
extern "C" {
#else
typedef struct Item8028E4B4 Item8028E4B4;
typedef struct Menu8028E500 Menu8028E500;
#endif
s16 MenuCascadeY(void);
s32 MenuItemStateAt(Item8028E4B4 *THIS);
s32 MenuItemStateDefault(void);
void MenuShowCursorOnInput(Menu8028E500 *MODEL, MenuProc *MENU);
void MenuPassLeftRight(struct Menu8028E500 *MODEL, MenuProc *MENU);
s32 MenuToggleHelp(void);
s32 MenuCancel(void);
char *MenuItemMessageDefault(void);
char *MenuItemLabelDefault(void);
char *MenuItemHelpDefault(void);
s32 MenuItemIconDefault(void);
s32 MenuItemPickDefault(void);
s32 MenuItemPressXNop(void);
s32 MenuItemPressZNop(void);
s32 MenuItemLeftRightNop(void);
s32 MenuItemIdleNop(void);
s32 MenuItemEnterNop(void);
s32 MenuItemLeaveNop(void);
ItemSlot *MenuItemSlotDefault(void);
s32 MenuCloseTicksDefault(void);
s32 MenuOpenTicksDefault(void);
s32 MenuRowHeightDefault(void);
s32 MenuItemsYDefault(void);
s32 MenuItemsXDefault(void);
Item8028E4B4 *MenuGetItem(const Menu8028E500 *THIS, s32 INDEX);
void MenuPlaceItemsNop(void);
f32 MenuDepthDefault(void);
s32 MenuOpensWithoutCursor(void);
char *MenuOpenSoundDefault(void);
void MenuOpenedNop(void);
s32 MenuHeightDefault(void);
s32 MenuWidthDefault(void);
void MenuClosedNop(void);
char *MenuCloseSoundDefault(void);
char *MenuErrorSoundDefault(void);
char *MenuCancelSoundDefault(void);
char *MenuSelectSoundDefault(void);
s32 MenuPressStartNop(void);
s32 MenuPressZNop(void);
char *MenuCursorSoundDefault(void);
char *MenuTitleDefault(void);
#ifdef __cplusplus
}
#endif

#endif
