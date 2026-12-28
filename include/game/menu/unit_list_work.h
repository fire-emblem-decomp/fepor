#ifndef GAME_UNIT_LIST_WORK_H
#define GAME_UNIT_LIST_WORK_H

#include "game/system/proc_view.h"

struct DrawerDA2C;
struct ResFixHdr;
struct GNode;

// a unit in the list, with what the pages show about it
typedef struct RowDA2C {
  Unit802BB9C4 *UNIT;
  struct GNode *MODEL;  // a second copy of its map model
  ItemRec *WEAPON;
  // who it can talk to in this chapter
  Unit802BB9C4 *TALKS_TO[4];
  // with that weapon
  u8 ATTACK, HIT, AVOID, CRITICAL, CRITICAL_AVOID, MIN_RANGE, MAX_RANGE, PAD23;
} RowDA2C;

#ifdef __MWERKS__
PORT_LAYOUT(UnitListNativeRowLayout, sizeof(RowDA2C) == 0x24 &&
  PORT_OFFSET(RowDA2C, MODEL) == 4 && PORT_OFFSET(RowDA2C, WEAPON) == 8 &&
  PORT_OFFSET(RowDA2C, TALKS_TO) == 0xC &&
  PORT_OFFSET(RowDA2C, ATTACK) == 0x1C)
#else
PORT_LAYOUT(UnitListHostRow32Layout, sizeof(RowDA2C) == 0x24 &&
  PORT_OFFSET(RowDA2C, MODEL) == 4 && PORT_OFFSET(RowDA2C, WEAPON) == 8 &&
  PORT_OFFSET(RowDA2C, TALKS_TO) == 0xC && PORT_OFFSET(RowDA2C, ATTACK) == 0x1C)
#endif

// what the list is for
typedef enum UnitListKind {
  // the units of one army, from the map menu. a picks where the map cursor goes
  UNIT_LIST_ARMY,
  // before a battle, a puts a unit on the map or takes it off
  UNIT_LIST_SALLY,
  // the same for the units that join later in the chapter
  UNIT_LIST_AUXILIARY,
  // everyone the player has, from the base
  UNIT_LIST_BASES,
  // who fights with the battle animation, from the options
  UNIT_LIST_ANIMATION
} UnitListKind;

// the labels of its script
typedef enum UnitListLabel {
  UNIT_LIST_CLOSE,
  UNIT_LIST_ROWS,
  UNIT_LIST_SCROLL_UP,
  UNIT_LIST_SCROLL_DOWN,
  UNIT_LIST_PAGE_LEFT,
  UNIT_LIST_PAGE_RIGHT,
  UNIT_LIST_HEADINGS,
  UNIT_LIST_STATUS,
  // the question whether to begin is open
  UNIT_LIST_BEGIN
} UnitListLabel;

typedef struct UnitListWork {
  void *LAYOUT;
  Proc802B0BB8 *DRAW_PROC;
  struct DrawerDA2C **PAGES;
  struct RowDA2C *ROWS;  // the rows, one for each unit
  struct ResFixHdr *IMAGE;
  void *LEFT_ARROW;
  void *RIGHT_ARROW;
  void *SCROLLBAR;
  void *CAPTION;
  // what a does with the unit in a row, null without one. answers whether it did anything
  s32 (*ON_PICK)(void *, void *);
  // the cursor as it is drawn, on its way to where it belongs
  s16 CURSOR_X;
  s16 CURSOR_Y;
  s16 CURSOR_WIDTH;
  s16 CURSOR_HEIGHT;
  u8 FACTION;
  u8 COUNT;  // how many rows
  s8 CURSOR;  // the row the cursor is in, below 0 while it is in the headings
  u8 PAGE;  // the page
  u8 PAGE_TICK;  // of the slide to another page
  s8 COLUMN;  // the heading the cursor is on
  u8 SORT;  // what the rows are sorted by, ten times the page and the column
  s8 SORT_ORDER;  // 1 or -1, the direction of the sort
  s16 PAGE_X;
  s16 SCROLL;  // how far the rows are scrolled, in pixels
  u8 KIND;  // a UnitListKind
  u8 PAGE_COUNT;
  u8 TICKS;
  u8 SCROLL_STEP;
} UnitListWork;

PROC_VIEW(UnitListProc, UnitListWork)
PORT_LAYOUT(UnitListWorkLayout,
  PORT_OFFSET(UnitListProc, W.LAYOUT) == 0x30 &&
  PORT_OFFSET(UnitListProc, W.DRAW_PROC) == 0x34 &&
  PORT_OFFSET(UnitListProc, W.PAGES) == 0x38 &&
  PORT_OFFSET(UnitListProc, W.ROWS) == 0x3c &&
  PORT_OFFSET(UnitListProc, W.IMAGE) == 0x40 &&
  PORT_OFFSET(UnitListProc, W.LEFT_ARROW) == 0x44 &&
  PORT_OFFSET(UnitListProc, W.RIGHT_ARROW) == 0x48 &&
  PORT_OFFSET(UnitListProc, W.SCROLLBAR) == 0x4c &&
  PORT_OFFSET(UnitListProc, W.CAPTION) == 0x50 &&
  PORT_OFFSET(UnitListProc, W.ON_PICK) == 0x54 &&
  PORT_OFFSET(UnitListProc, W.CURSOR_X) == 0x58 &&
  PORT_OFFSET(UnitListProc, W.CURSOR_Y) == 0x5a &&
  PORT_OFFSET(UnitListProc, W.CURSOR_WIDTH) == 0x5c &&
  PORT_OFFSET(UnitListProc, W.CURSOR_HEIGHT) == 0x5e &&
  PORT_OFFSET(UnitListProc, W.FACTION) == 0x60 &&
  PORT_OFFSET(UnitListProc, W.COUNT) == 0x61 &&
  PORT_OFFSET(UnitListProc, W.CURSOR) == 0x62 &&
  PORT_OFFSET(UnitListProc, W.PAGE) == 0x63 &&
  PORT_OFFSET(UnitListProc, W.PAGE_TICK) == 0x64 &&
  PORT_OFFSET(UnitListProc, W.COLUMN) == 0x65 &&
  PORT_OFFSET(UnitListProc, W.SORT) == 0x66 &&
  PORT_OFFSET(UnitListProc, W.SORT_ORDER) == 0x67 &&
  PORT_OFFSET(UnitListProc, W.PAGE_X) == 0x68 &&
  PORT_OFFSET(UnitListProc, W.SCROLL) == 0x6a &&
  PORT_OFFSET(UnitListProc, W.KIND) == 0x6c &&
  PORT_OFFSET(UnitListProc, W.PAGE_COUNT) == 0x6d &&
  PORT_OFFSET(UnitListProc, W.TICKS) == 0x6e &&
  PORT_OFFSET(UnitListProc, W.SCROLL_STEP) == 0x6f)

#endif
