// the outfit of the base (BasesOutfitProc, outfit.c): the roster at the top, the bag of the unit the hand is on, and a menu for
// what to do with it
#ifndef GAME_OUTFIT_IDS_H
#define GAME_OUTFIT_IDS_H

// the index into the WINDOWS of the process. their ids are 0x100 and up in the same order
typedef enum OutfitWindow {
  OUTFIT_UNITS,
  OUTFIT_SUMMARY,
  // the line that says to choose a unit
  OUTFIT_CHOOSE_UNIT,
  OUTFIT_ITEMS,
  // the bag of the other unit in a trade
  OUTFIT_PARTNER_ITEMS,
  // the items of everyone, or those of the convoy
  OUTFIT_GRID,
  // who has the item the hand is on in that grid
  OUTFIT_ITEM_OWNER
} OutfitWindow;

typedef enum OutfitWindowId {
  OUTFIT_UNITS_ID = 0x100,
  OUTFIT_SUMMARY_ID,
  OUTFIT_CHOOSE_UNIT_ID,
  OUTFIT_ITEMS_ID,
  OUTFIT_PARTNER_ITEMS_ID,
  OUTFIT_GRID_ID,
  // these two and the last one are only in the list of the process
  OUTFIT_QUESTION_ID,
  OUTFIT_STATS_ID,
  OUTFIT_ITEM_OWNER_ID,
  OUTFIT_CONVOY_COUNT_ID
} OutfitWindowId;

// what the menu of a unit leaves in the MODE of lbl_802F99A8, the script lbl_8029E73C goes on from there
typedef enum OutfitChoice {
  OUTFIT_CHOICE_TRADE = 0x80,
  OUTFIT_CHOICE_LIST,
  OUTFIT_CHOICE_CONVOY,
  OUTFIT_CHOICE_STORE_ALL,
  OUTFIT_CHOICE_EQUIP,
  OUTFIT_CHOICE_UNEQUIP,
  OUTFIT_CHOICE_USE,
  OUTFIT_CHOICE_DISCARD,
  OUTFIT_CHOICE_ARMORY,
  OUTFIT_CHOICE_ITEM_SHOP,
  OUTFIT_CHOICE_SECONDHAND,
  OUTFIT_CHOICE_FORGE
} OutfitChoice;

// the same for the menu of the convoy
typedef enum ConvoyChoice {
  CONVOY_CHOICE_TAKE = 0x80,
  CONVOY_CHOICE_STORE
} ConvoyChoice;

// the labels of lbl_8029E73C
typedef enum OutfitLabel {
  OUTFIT_AT_CHOOSE_UNIT = 0x05,
  OUTFIT_AT_MENU,
  OUTFIT_AT_MENU_CHOSEN,
  // a trade with another unit
  OUTFIT_AT_TRADE = 0x09,
  OUTFIT_AT_TRADE_PARTNERS,
  OUTFIT_AT_TRADE_CHOOSE_PARTNER,
  OUTFIT_AT_TRADE_LEAVE,
  // a trade by item, from the list of what everyone has
  OUTFIT_AT_LIST,
  OUTFIT_AT_LIST_SHOW,
  OUTFIT_AT_LIST_CHOOSE,
  // the item is from the convoy, so only the slot it goes to is left to choose
  OUTFIT_AT_LIST_CHOOSE_SLOT,
  // the item is another unit's, the trade window opens
  OUTFIT_AT_LIST_TRADE,
  OUTFIT_AT_LIST_LEAVE,
  OUTFIT_AT_EQUIP,
  OUTFIT_AT_EQUIP_CHOOSE,
  OUTFIT_AT_EQUIP_LEAVE,
  OUTFIT_AT_UNEQUIP,
  OUTFIT_AT_UNEQUIP_CHOOSE,
  OUTFIT_AT_UNEQUIP_LEAVE,
  OUTFIT_AT_USE,
  OUTFIT_AT_USE_CHOOSE,
  OUTFIT_AT_USE_DONE,
  OUTFIT_AT_USE_LEAVE,
  // the outfit opens again after an item that was shown on a screen of its own
  OUTFIT_AT_USE_REOPEN,
  OUTFIT_AT_CONVOY,
  OUTFIT_AT_CONVOY_MENU,
  OUTFIT_AT_CONVOY_MENU_AGAIN,
  OUTFIT_AT_CONVOY_MENU_CHOSEN,
  // from the convoy to the unit
  OUTFIT_AT_TAKE,
  OUTFIT_AT_TAKE_CHOOSE,
  OUTFIT_AT_TAKE_LEAVE,
  // from the unit to the convoy
  OUTFIT_AT_STORE,
  OUTFIT_AT_STORE_CHOOSE,
  OUTFIT_AT_STORE_LEAVE,
  OUTFIT_AT_STORE_ALL,
  OUTFIT_AT_CONVOY_LEAVE,
  OUTFIT_AT_DISCARD,
  OUTFIT_AT_DISCARD_CHOOSE,
  OUTFIT_AT_DISCARD_LEAVE,
  OUTFIT_AT_ARMORY,
  OUTFIT_AT_ITEM_SHOP,
  OUTFIT_AT_SECONDHAND,
  OUTFIT_AT_FORGE,
  // back from the status screen, and from the unit list
  OUTFIT_AT_STATUS_CLOSED,
  OUTFIT_AT_UNIT_LIST_CLOSED,
  OUTFIT_AT_LEAVE = 0x35
} OutfitLabel;

#endif
