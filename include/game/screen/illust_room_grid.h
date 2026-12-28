#ifndef GAME_ILLUST_ROOM_GRID_H
#define GAME_ILLUST_ROOM_GRID_H

#include "game/gfx/texture_palette.h"
#include "game/gfx/scroll_arrow_record.h"

// an illustration: the key of its title, in the first set the person it shows, and its file
typedef struct IllustEntry {
  char *LABEL;
  char *PATH;
} IllustEntry;

// the sets of the illustration room, the MODE. the last three are art of the older games on the gba (SYSTEM_ART_BINDING_BLADE and
// the others)
#define ILLUST_SET_CUBE 1
#define ILLUST_SET_GBA1 2
#define ILLUST_SET_GBA2 3
#define ILLUST_SET_GBA3 4

// the titles stand in rows of three, eight rows show at once
#define ILLUST_IN_ROW 3
#define ILLUST_ROWS_SHOWN 8

// the FLAGS, what is drawn
#define ILLUST_SHOWS_HAND 0x1
#define ILLUST_SHOWS_PICTURE 0x2
#define ILLUST_SHOWS_TITLE 0x4
// two marks beside the entry that swing up and down, in place of the hand
#define ILLUST_SHOWS_MARKS 0x8

// the plates with the names of the sets, those that are open
typedef struct IllustMenu {
  u8 ACTIVE;
  u8 COUNT;
  u8 IDS[4];
} IllustMenu;

typedef struct IllustGrid {
  // window/illustroom.tpl
  ResFixHdr *PICTURES;
  // the illustration that is shown
  ResFixHdr *PREVIEW;
  s32 FLAGS;
  // the plate and the title the cursor is on
  s16 MENU_CURSOR;
  s16 SELECTED;
  u8 OLD_MODE;
  u8 MODE;
  s16 CURSOR_X, CURSOR_Y;
  // the ticks the cursor still needs from FROM to TO
  s16 MOVE_TICKS;
  s16 FROM_X, FROM_Y;
  s16 TO_X, TO_Y;
  IllustMenu MENU;
  // the plate with the name of the set over the titles
  u8 SHOW_GROUP;
  u8 GROUP;
  u8 SHOW_GRID;
  u8 COUNT;
  s16 GRID_HEIGHT;
  // the first row that shows, and how much of a row the titles are still away from it
  s16 SCROLL;
  f32 SCROLL_REST;
  IllustEntry *ENTRIES;
  // the backgrounds of the last set and of this one fade into each other
  s16 OLD_ALPHA;
  s16 ALPHA;
  char GROUP_TITLE[0x18];
  // the line at the bottom that says what the buttons do
  char HINTS[0x60];
  char PREVIEW_PATH[0x28];
  Arrow80057BE4 *UP;
  Arrow80057BE4 *DOWN;
  struct TutorialScrollBar *SCROLLBAR;
} IllustGrid;

// the rows the titles of a set take
static inline s32 illust_rows(IllustGrid *GRID) {
  s32 ROWS = GRID->COUNT / ILLUST_IN_ROW;
  if (GRID->COUNT % ILLUST_IN_ROW > 0) {
    ROWS++;
  }
  return ROWS;
}

PORT_LAYOUT(IllustGridNativeLayout, sizeof(IllustGrid) == 0xE8 &&
  PORT_OFFSET(IllustGrid, ENTRIES) == 0x34 &&
  PORT_OFFSET(IllustGrid, PREVIEW_PATH) == 0xB4 &&
  PORT_OFFSET(IllustGrid, SCROLLBAR) == 0xE4)

#endif
