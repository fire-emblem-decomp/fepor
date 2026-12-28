#ifndef GAME_ITEM_GRID_NATIVE_H
#define GAME_ITEM_GRID_NATIVE_H

#include "game/bases/item_grid_classes.h"
#include "game/pt_copy.h"
#include "game/menu/ui_constructors.h"

// a list of items in tabs, one row each. the convoy, the outfit screen and the shops show their items in one
struct Ctor8017B60C : V8029C270 {
  virtual ~Ctor8017B60C();
  virtual void V8();  // sets the client area and makes the scroll bar
  virtual void select_tab(s32 TAB);
  virtual s32 selected_tab() const;
  virtual void restore_tab();  // the one the last grid was on
  virtual s32 item_tab(ItemSlot &ITEM);  // an ItemTab
  virtual PtCopy selection_position() const;
  virtual s32 allow_item(const ItemSlot *const *ITEM);
  virtual void draw_item(s16 X, s16 Y, s32 Z, ItemSlot **ITEM, s32 ACTIVE);
  virtual void draw_selected_row(s32 X, s32 Y, s16 WIDTH, s32 HEIGHT, s32 FOCUS);
  virtual void draw_panel(BasesListProc *OWNER);
  virtual void flip_page(Proc802B0BB8 *OWNER, s32 PAGE, s32 DIRECTION);

  // the scroll bar
  void *SCROLLBAR;
  // whether the cursor shows, and the dark one at the row F7A
  u8 SHOW_CURSOR, SHOW_MARKED;
  // the first visible row and the selected row of each tab (the host class keeps them in the other order)
  s16 SCROLL_ROWS[11];
  s16 SELECTIONS[11];
  s16 MARKED_ROW;
  // where the cursor is drawn, and how many rows show
  s16 CURSOR_X, CURSOR_Y, VISIBLE_ROWS;
  // how far the rows still have to scroll
  f32 SCROLL_LEFT;
  // where the rows start, and how far a page flip has moved them
  s16 ITEMS_X, ITEMS_Y, SLIDE_X, SLIDE_Y;
  // the tabs
  LinkList LISTS[11];
  Pt8014071C CLIP_CORNER, CLIP_END;
  // shows the portrait of the one who has the item: 0 not, 1 or 2 the large one, else the small one
  s32 PORTRAIT;
  // whether an item can be picked, NULL for all
  u8 (*ALLOWS)(s32 **, sptr);
  sptr CALLBACK_CONTEXT;
};

// the row of tabs above it
struct Ctor8017B370 : V8029C298 {
  virtual ~Ctor8017B370();
  s32 TAB;
  IconSheet8005A498Native ICONS;
  V8029F5E0 FIRST, LAST;
};

PORT_LAYOUT(ItemGridNativeLists, PORT_OFFSET(Ctor8017B60C, SCROLL_ROWS) == 0x4E && PORT_OFFSET(Ctor8017B60C, SELECTIONS) == 0x64 &&
  PORT_OFFSET(Ctor8017B60C, MARKED_ROW) == 0x7A && PORT_OFFSET(Ctor8017B60C, LISTS) == 0x90 && sizeof(Ctor8017B60C) == 0x124 + sizeof(sptr))
PORT_LAYOUT(ItemGridNativeTabSize, sizeof(Ctor8017B370) == sizeof(ItemGridTabNative))
PORT_LAYOUT(ItemGridNativeTabArrows, PORT_OFFSET(Ctor8017B370, FIRST) == 0x88 &&
  PORT_OFFSET(Ctor8017B370, LAST) == 0xB0)

#endif
