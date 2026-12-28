// the preparations for a battle (sally.c)
#ifndef GAME_SALLY_IDS_H
#define GAME_SALLY_IDS_H

// the entries of the menu, the MODE of lbl_802F99A8 when one is picked. SALLY_LAST_CHOICE has the last one
typedef enum SallyChoice {
  SALLY_SELECT_MEMBERS = 0x80,
  SALLY_CHANGE_PLACES,
  SALLY_VIEW_MAP,
  SALLY_OUTFIT,
  SALLY_TO_BASES,
  SALLY_STATUS,
  SALLY_OPTIONS,
  SALLY_SAVE,
  SALLY_BEGIN
} SallyChoice;

// the labels of BMapSallyProc
typedef enum SallyLabel {
  SALLY_AT_MENU = 1,
  SALLY_AT_PICK_FIRST,
  SALLY_AT_VIEW_MAP = 4,
  SALLY_AT_PICK_SECOND = 6,
  SALLY_AT_OUTFIT = 8,
  SALLY_AT_BEGIN,
  SALLY_AT_ASK_BASES = 0xB,
  SALLY_AT_SELECT_MEMBERS = 0xD,
  SALLY_AT_STATUS,
  SALLY_AT_OPTIONS,
  SALLY_AT_SAVE,
  SALLY_AT_UNIT_WINDOW,
  SALLY_AT_BASES,
  SALLY_AT_END
} SallyLabel;

// the labels of BMapSallyCursorProc: the cursor goes over all tiles, or from one place to the next
#define SALLY_CURSOR_FREE 0
#define SALLY_CURSOR_ON_PLACES 1

#endif
