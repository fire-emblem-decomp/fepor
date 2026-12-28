#ifndef GAME_UNIT_LIST_PAGE_H
#define GAME_UNIT_LIST_PAGE_H

// the unit list of unit_list.c

#include "game/unit/unit_record.h"
#include "game/menu/unit_list_work.h"

#pragma push
#pragma cplusplus on

// the pages of the list, also the row of each one's headings and of its title in the picture
typedef enum UnitListPage {
  PAGE_STATUS,
  PAGE_STATS,
  PAGE_WEAPON,
  PAGE_COMBAT,
  PAGE_LINK,
  PAGE_RANKS,
  PAGE_TALK,
  PAGE_SKILLS,
  PAGE_ANIMATION
} UnitListPage;

// one page of the list, 0x50 bytes with the vtable at 0x4C. column 0 is the name, which every page has
struct DrawerDA2C {
  char TEXT[0x20];
  u8 COLUMNS;
  u8 HEADINGS;  // how many of them the cursor can go to
  u8 PAGE;
  s16 COLUMN_X[10];
  s16 CURSOR_X[10];
  virtual const char *v0(RowDA2C *ROW, s32 COLUMN);  // the text of a cell
  virtual s32 v1(RowDA2C *ROW, s32 COLUMN);  // what the rows are sorted by, the highest first
  virtual sptr v2(s32 COLUMN);  // the help text of a heading
  virtual void v3(void *IMAGE, f32 X, f32 Y);  // draws the title
  virtual void v4(void *IMAGE, f32 X, f32 Y);  // draws the headings
  virtual void v5(RowDA2C *ROW, s32 COLOR, s32 COLUMN, f32 X, f32 Y);  // draws a cell
  virtual void v6(s32 COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM);  // the part of the picture that marks the sort
};

typedef UnitListProc MenuDA2C;

extern "C" {
void UnitListDrawPage(DrawerDA2C *arg0, MenuDA2C *arg1, s32 arg2);
void UnitListDraw(u8 *arg0);
void UnitListDrawNames(MenuDA2C *arg0);
void UnitListDrawTitle(MenuDA2C *arg0);
void UnitListDrawModels(MenuDA2C *arg0);
void UnitListDrawCursor(MenuDA2C *arg0);
void UnitListSort(MenuDA2C *arg0);
}
#pragma pop

#endif
