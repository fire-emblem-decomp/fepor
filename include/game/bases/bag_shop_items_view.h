// the record the BagShopItemsNew family reads and writes (address-based name, moved from the private view in shop.c as it was)
#ifndef GAME_BAG_SHOP_ITEMS_VIEW_H
#define GAME_BAG_SHOP_ITEMS_VIEW_H
typedef struct {
  void *VT;
  u8 PAD[0x5C];
  s32 X60;
} Rec80195BB4;
#endif
