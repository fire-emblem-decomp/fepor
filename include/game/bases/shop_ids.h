// the armory and the item shop of the base (BasesWeaponShopProc, shop.c): a list of what they have, then who gets it, the
// convoy too, and the question whether to buy
#ifndef GAME_SHOP_IDS_H
#define GAME_SHOP_IDS_H

// which of the two it is, the KIND of the process
#define SHOP_ARMORY 0
#define SHOP_ITEMS 1

// the index into the WINDOWS of the process
typedef enum ShopWindow {
  SHOP_GRID,
  SHOP_BUYERS,
  // the bag of the unit the hand is on, only the half the item goes into
  SHOP_BAG,
  // in its place while the hand is on the convoy
  SHOP_CONVOY
} ShopWindow;

typedef enum ShopWindowId {
  SHOP_GRID_ID,
  // price and gold
  SHOP_PRICE_ID,
  // the item that was picked
  SHOP_ITEM_ID,
  SHOP_BUYERS_ID,
  // the unit that gets the item, while the shop asks
  SHOP_SUMMARY_ID,
  SHOP_BAG_ID,
  SHOP_CONVOY_ID
} ShopWindowId;

// the labels of its script lbl_802A03C0
typedef enum ShopLabel {
  SHOP_AT_OPEN,
  SHOP_AT_WELCOME,
  SHOP_AT_SHOW_ITEMS,
  // waits for a choice, then for the answer to "buy or not"
  SHOP_AT_CHOOSE_ITEM,
  SHOP_AT_ITEM_CHOSEN,
  SHOP_AT_MAKE_BUYERS,
  SHOP_AT_SHOW_BUYERS,
  SHOP_AT_CHOOSE_BUYER,
  SHOP_AT_BOUGHT,
  SHOP_AT_CONFIRM_UNIT,
  SHOP_AT_CONFIRM_CONVOY,
  SHOP_AT_NO_MONEY,
  SHOP_AT_BAG_FULL,
  // a laguz can't use weapons. no command leads here
  SHOP_AT_LAGUZ,
  SHOP_AT_CONVOY_FULL,
  SHOP_AT_STATUS_CLOSED,
  SHOP_AT_UNIT_LIST_CLOSED,
  SHOP_AT_LEAVE
} ShopLabel;

// the index into the TEXTS of the process, message ids that begin with MESS_WSHOP_ or MESS_ISHOP_
typedef enum ShopText {
  SHOP_NAME,
  SHOP_WELCOME,
  SHOP_ASK_OTHER_YES,
  SHOP_ASK_OTHER_NO,
  SHOP_ASK_CONFIRM,
  SHOP_ASK_WHOM,
  SHOP_ASK_WHOM_CONFIRM,
  SHOP_ASK_WAREHOUSE,
  SHOP_NOMONEY_NG,
  SHOP_NOMONEY_NG_NEXT,
  SHOP_ITEMMAX_NG,
  SHOP_ITEMMAX_NG_NEXT,
  SHOP_ANIMAL_NG,
  SHOP_ANIMAL_NG_NEXT,
  SHOP_WHMAX_NG,
  SHOP_WHMAX_NG_NEXT,
  SHOP_THANKS,
  // the help lines
  SHOP_HELP_ITEMS,
  SHOP_HELP_BUYERS,
  SHOP_HELP_CONFIRM,
  SHOP_HELP_WELCOME,
  SHOP_HELP_REFUSED,
  SHOP_HELP_THANKS,
  SHOP_EXIT
} ShopText;

#endif
