#ifndef GAME_ITEM_GRID_CLASSES_H
#define GAME_ITEM_GRID_CLASSES_H

#include "m2c/m2c_prelude.h"

#include "game/item/item_slot.h"

struct Unit802BB9C4;

// the payload of an item grid list entry, which ItemListSelected returns for the selected one
typedef struct ItemGridSelection {
  ItemSlot *ITEM;
  struct Unit802BB9C4 *UNIT;
} ItemGridSelection;

#ifdef __MWERKS__
#include "game/gfx/icon_sheet_class.h"
#include "game/bases/item_grid_record.h"

typedef struct ItemGridTabNative {
  Win8029C298 BASE;
  s32 TAB;
  IconSheet8005A498Native ICONS;
  u8 ARROWS[2][0x28];
} ItemGridTabNative;

typedef struct ItemGridTabWindowNative {
  Win8017B60C BASE;
  sptr CONTEXT;
  ItemGridTabNative *TABS;
} ItemGridTabWindowNative;

typedef struct ShopItemGridNative {
  Win8017B60C BASE;
  sptr CONTEXT;
  f32 SCALE;
} ShopItemGridNative;

typedef struct TradeDetailNative {
  Win8029C298 BASE;
  s16 F3C, F3E;
  const ItemGridSelection *ROW;
  struct Unit802BB9C4 *UNIT;
} TradeDetailNative;

PORT_LAYOUT(ItemGridTabNativeIndex, PORT_OFFSET(ItemGridTabNative, TAB) == 0x3C)
PORT_LAYOUT(ItemGridTabNativeIcons, PORT_OFFSET(ItemGridTabNative, ICONS) == 0x40)
PORT_LAYOUT(ItemGridTabNativeSize, sizeof(ItemGridTabNative) == 0xD8)
PORT_LAYOUT(ItemGridTabWindowNativeTabs, PORT_OFFSET(ItemGridTabWindowNative, TABS) == 0x128)
PORT_LAYOUT(ShopItemGridNativeScale, PORT_OFFSET(ShopItemGridNative, SCALE) == 0x128)
PORT_LAYOUT(ShopItemGridNativeScroll, PORT_OFFSET(Win8017B60C, F48) == 0x48)
PORT_LAYOUT(TradeDetailNativeRow, PORT_OFFSET(TradeDetailNative, ROW) == 0x40)
PORT_LAYOUT(TradeDetailNativeUnit, PORT_OFFSET(TradeDetailNative, UNIT) == 0x44)
PORT_LAYOUT(TradeDetailNativeSize, sizeof(TradeDetailNative) == 0x48)
#endif

#ifndef __MWERKS__
#include "game/menu/window_scrollbar.h"
#include "game/gfx/icon_sheet_class.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/gfx/texture_palette.h"
#include "game/item/item_slot.h"
#include "game/gxcolor.h"

struct Proc802B0BB8;
struct Unit802BB9C4;

struct ItemGridEntry : Link, ItemGridSelection {};

struct ItemGridEntries : LinkList {
  ItemGridEntries();
  ~ItemGridEntries();
  ItemGridEntries(const ItemGridEntries &) = delete;
  ItemGridEntries &operator=(const ItemGridEntries &) = delete;
  void append(ItemSlot *ITEM, Unit802BB9C4 *UNIT);
  void sort();
  ItemGridEntry *at(s16 INDEX);
};

struct Ctor8017B60C : V8029C270 {
  Ctor8017B60C(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
  static void *operator new(PORT_SIZE_T SIZE) throw();
  static void operator delete(void *OBJECT) throw();
  virtual ~Ctor8017B60C();
  virtual void V8();
  void V4(BasesListProc *CONTEXT) override;
  void V5(BasesListProc *CONTEXT) override;
  void V6() override;
  void input_with_flags(s32 FLAGS) override;
  void input_with_context(BasesListProc *CONTEXT) override;
  virtual void draw_item(ItemSlot *ITEM, u8 ACTIVE, s16 X, s16 Y);
  virtual void draw_selected_row(s16 Y, u8 FOCUS);
  virtual void draw_panel(BasesListProc *OWNER);
  virtual void select_tab(s32 TAB);
  virtual s32 selected_tab() const;
  virtual s32 item_tab(ItemSlot &ITEM);
  void append(ItemSlot *ITEM, Unit802BB9C4 *UNIT);
  void append_unit(Unit802BB9C4 *UNIT);
  void append_group(s32 GROUP);
  void append_convoy();
  void sort();
  void remove(ItemSlot *ITEM);
  void select_index(s16 INDEX);
  s16 slot_index(s32 TAB, const ItemSlot *ITEM) const;
  ItemGridEntry *selection();
  CtorSize selection_position() const;
  void refresh_scrollbar();
  void flip_page(Proc802B0BB8 *OWNER, s32 PAGE, s32 DIRECTION);

  WindowScrollBar *SCROLLBAR;
  u8 SHOW_CURSOR, SHOW_MARKED;
  s16 SELECTIONS[11];
  s16 SCROLL_ROWS[11];
  s16 MARKED_ROW = 0;
  s16 CURSOR_X, CURSOR_Y, VISIBLE_ROWS;
  f32 SCROLL_LEFT;
  s16 ITEMS_X, ITEMS_Y, SLIDE_X, SLIDE_Y;
  ItemGridEntries LISTS[11];
  Rect16 CLIP;
  s32 PORTRAIT;
  u8 (*ALLOWS)(const ItemSlot *const *, sptr);
  sptr CALLBACK_CONTEXT;
};

struct ItemGridIcons final : IconSheet8005A498 {
  ItemGridIcons();
  const char *path() const override;
  virtual void draw_tab(s16 X, s16 Y, s16 Z, GXColor COLOR, u16 FLAGS, s32 INDEX);
};

struct Ctor8017B370 : V8029C298 {
  Ctor8017B370(s32 X, s32 Y, s32 LAYER);
  virtual ~Ctor8017B370();
  static void *operator new(PORT_SIZE_T SIZE) throw();
  static void operator delete(void *OBJECT) throw();
  virtual void V4(BasesListProc *OWNER);
  virtual void V5(BasesListProc *OWNER);
  void input_with_context(BasesListProc *CONTEXT) override;

  s32 TAB;
  ItemGridIcons ICONS;
  V8029F5E0 FIRST;
  V8029F5E0 LAST;
};

struct ItemGridTabWindow : Ctor8017B60C {
  ItemGridTabWindow(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
  virtual ~ItemGridTabWindow();
  virtual void select_tab(s32 TAB);
  virtual s32 selected_tab() const;
  virtual s32 item_tab(ItemSlot &ITEM);
  void draw_selected_row(s16 Y, u8 FOCUS) override;
  Ctor8017B370 *TABS;
};

struct SecondhandItemGridWindow : ItemGridTabWindow {
  SecondhandItemGridWindow(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
  void draw_item(ItemSlot *ITEM, u8 ACTIVE, s16 X, s16 Y) override;
};

struct ShopItemGridWindow : Ctor8017B60C {
  ShopItemGridWindow(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
  void draw_item(ItemSlot *ITEM, u8 ACTIVE, s16 X, s16 Y) override;
  void draw_panel(BasesListProc *OWNER) override;
  f32 SCALE;
};
#endif

#endif

// the item grid window operations that other windows call. mwcc reads these from its c++ regions, where the class is
// declared and only the pointer is needed
#if defined(__cplusplus) && !defined(GAME_MENU8017B60C_CPP_H)
#define GAME_MENU8017B60C_CPP_H
struct Ctor8017B60C;
struct Unit802BB9C4;
extern "C" ItemGridSelection *ItemListSelected(Ctor8017B60C *WINDOW);
extern "C" void ItemListRemove(Ctor8017B60C *WINDOW, ItemSlot *ITEM);
extern "C" void ItemListRefreshUnit(Ctor8017B60C *WINDOW, Unit802BB9C4 *UNIT);
extern "C" void ItemListClampSelection(Ctor8017B60C *WINDOW);
#endif
