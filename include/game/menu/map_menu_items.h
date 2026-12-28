#ifndef GAME_MAP_MENU_ITEMS_H
#define GAME_MAP_MENU_ITEMS_H

#ifdef __MWERKS__
extern void *lbl_80375A60;
extern void *lbl_80375D7C;
#else
// the items of the map system menu are objects of the item classes in game/menu/menu_model.h
#ifdef __cplusplus
class Item8028E4B4;
#else
typedef struct Item8028E4B4 Item8028E4B4;
#endif

PORT_C_BEGIN
extern Item8028E4B4 *lbl_80290EF0[6];
extern Item8028E4B4 *lbl_80290F08[6];
extern Item8028E4B4 *lbl_80375090[2];
#ifndef __cplusplus
typedef struct DebugMenuItemView {
  const struct DebugMenuItemMethods *DISPATCH;
} DebugMenuItemView;
PORT_LAYOUT(DebugMenuItemSize, sizeof(DebugMenuItemView) == 4)
extern DebugMenuItemView lbl_80375A60;
extern DebugMenuItemView lbl_80375C64;
extern DebugMenuItemView lbl_80375D7C;
#endif
PORT_C_END

#endif
#endif
