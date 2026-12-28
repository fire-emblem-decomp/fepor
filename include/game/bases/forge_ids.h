// the forge of the base (BasesForgeProc, forge.c): the family, the weapon, its stats, its name and its colour, then who gets
// it, as in the shops (shop_ids.h)
#ifndef GAME_FORGE_IDS_H
#define GAME_FORGE_IDS_H

// the index into the WINDOWS of the process
typedef enum ForgeWindow {
  FORGE_FAMILIES,
  FORGE_WEAPONS,
  FORGE_STATS,
  // icon and name of the weapon
  FORGE_ITEM,
  // its model. magic has none
  FORGE_MODEL,
  FORGE_BUYERS,
  FORGE_COLORS
} ForgeWindow;

typedef enum ForgeWindowId {
  FORGE_FAMILIES_ID,
  FORGE_WEAPONS_ID,
  // price and gold
  FORGE_PRICE_ID,
  FORGE_ITEM_ID = 4,
  FORGE_MODEL_ID,
  FORGE_STATS_ID,
  FORGE_COLORS_ID,
  FORGE_BUYERS_ID,
  // the unit that gets the weapon, while the forge asks
  FORGE_SUMMARY_ID,
  FORGE_BAG_ID,
  FORGE_CONVOY_ID
} ForgeWindowId;

// the fifth family. a tome has no model and no colour
#define FORGE_FAMILY_MAGIC 4

// the labels of its script lbl_802A16F8
typedef enum ForgeLabel {
  FORGE_AT_WELCOME = 1,
  FORGE_AT_SHOW_FAMILIES,
  FORGE_AT_CHOOSE_FAMILY,
  FORGE_AT_FAMILY_CHOSEN,
  FORGE_AT_SHOW_WEAPONS,
  FORGE_AT_ASK_WEAPON,
  FORGE_AT_CHOOSE_WEAPON,
  FORGE_AT_CONFIRM_WEAPON,
  FORGE_AT_NOTHING,
  FORGE_AT_MAKE_STATS,
  FORGE_AT_SHOW_STATS,
  // waits for the end of the changes, then for the answer to "forge it or not", which takes the money
  FORGE_AT_CHANGE_STATS,
  FORGE_AT_FORGED,
  FORGE_AT_ASK_NAME,
  FORGE_AT_TAKE_NAME_ANSWER,
  FORGE_AT_ENTER_NAME,
  FORGE_AT_NAMED,
  FORGE_AT_MAKE_COLORS,
  FORGE_AT_SHOW_COLORS,
  FORGE_AT_CHOOSE_COLOR,
  FORGE_AT_COLOR_CHOSEN,
  FORGE_AT_MAKE_BUYERS,
  FORGE_AT_SHOW_BUYERS,
  FORGE_AT_CHOOSE_BUYER,
  FORGE_AT_GIVEN,
  FORGE_AT_CONFIRM_UNIT,
  FORGE_AT_CONFIRM_CONVOY,
  FORGE_AT_NO_MONEY_FOR_WEAPON,
  FORGE_AT_NO_MONEY_FOR_STATS,
  FORGE_AT_BAG_FULL,
  // a laguz can't use weapons. no command leads here
  FORGE_AT_LAGUZ,
  FORGE_AT_NO_ROOM,
  FORGE_AT_CONVOY_FULL,
  FORGE_AT_STATUS_CLOSED,
  FORGE_AT_UNIT_LIST_CLOSED,
  FORGE_AT_NOTHING_FORGED,
  FORGE_AT_LEAVE,
  FORGE_AT_THANKS
} ForgeLabel;

// the index into HELP of the messages, the line at the bottom
typedef enum ForgeHelp {
  FORGE_HELP_CHOOSE,
  FORGE_HELP_BUYERS,
  FORGE_HELP_STATS,
  FORGE_HELP_CHANGE_STAT,
  FORGE_HELP_COLORS,
  FORGE_HELP_WELCOME,
  FORGE_HELP_REFUSED,
  FORGE_HELP_THANKS,
  FORGE_HELP_CONFIRM
} ForgeHelp;

#endif
