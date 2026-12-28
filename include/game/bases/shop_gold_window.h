// the shop window with the gold, as far as ShopGoldWindowCount needs it
#ifndef GAME_SHOP_GOLD_WINDOW_H
#define GAME_SHOP_GOLD_WINDOW_H
#include "game/item/item_record.h"
#ifdef __MWERKS__
typedef struct { u8 PREFIX[0x3C]; ItemRec *SELECTED; } Rec80191F14;
#define shop_stock_item(WINDOW) ((WINDOW)->SELECTED)
#else
typedef struct V802A031C Rec80191F14;
struct V802A0384;
struct Unit802BB9C4;
PORT_C_BEGIN
ItemRec *shop_stock_item(const Rec80191F14 *WINDOW);
struct Unit802BB9C4 *shop_detail_unit(const struct V802A0384 *WINDOW);
PORT_C_END
#endif
#endif
