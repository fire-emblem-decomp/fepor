#include "m2c/m2c_prelude.h"
#include "game/proto/text_draw.h"
#include "game/proto/arena.h"
#include "game/float_consts.h"
#include "game/native_vtbl.h"
#include "game/bases/item_list_last_tab.h"
#ifdef PORT_GAME_SDK
#include <ansi_files.h>
#endif
#ifndef __MWERKS__
#include "game/bases/bases_help_window.h"
#endif
#include "game/menu/ref_window_vtbl.h"
#include "game/system/proc_record.h"
#include "game/proto/help_window.h"
#include "game/window_and_item_vtbl.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/game_new.h"
#include "game/bases/item_list_page_flip_work.h"
#include "game/menu/list_window_record.h"
#include "game/event/face_work.h"
#include "game/item/item_slot.h"
#include "game/bases/item_tabs.h"
#include "game/unit/unit_record.h"
#include "game/list_link.h"
#ifdef __MWERKS__
#include "game/bases/item_grid_classes.h"
#endif
PORT_C_BEGIN
#include "game/proto/proc.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/menu_functions.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bases_draw.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/bases/outfit_grid_vtbl.h"
#include "game/bases/secondhand_grid_vtbl.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/menu/help_window_record.h"
#include "game/bases/shop_grid_vtbl.h"
#include "game/proto/item.h"
#include "game/proto/unit_stats.h"
#include "game/proto/face.h"
#include "game/proto/texture_image.h"
#ifndef __MWERKS__
PORT_C_END
#pragma cplusplus on
#include "game/bases/item_grid_classes.h"
#include "game/menu/window_member_actions.h"
#include "game/proto/item_draw.h"
#include "game/unit/unit_lists.h"
#include "game/item/convoy_items.h"
#include "game/bases/bases_work.h"
PORT_C_BEGIN
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "ItemListPageFlipProc";
  P[5] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[6] = "MESS_NOTHING";
  P[7] = "SFX_SYS_CURSOR_WINDOW_MOVE2";
  P[8] = "window/icon.tpl";
  P[9] = "Memory allocation failure";
}
#pragma push
PORT_C_END
#pragma cplusplus on
extern "C" {
void ItemListPageFlipSlideIn(ItemListPageFlipProc *PROC);
}
#pragma pop
PORT_C_BEGIN
#pragma push
PORT_C_END
#pragma cplusplus on
extern "C" {
void ItemListPageFlipChangeTab(ItemListPageFlipProc *PROC);
}
#pragma pop
PORT_C_BEGIN
void ItemListPageFlipSlideOut(ItemListPageFlipProc *PROC);
void ItemListPageFlipInit(void *PROC);
void ItemListPageFlipEnd(void *PROC);
void ListClear(LinkList *LIST);
extern void * lbl_8029C358[];
extern u32 lbl_8029C364[];
extern u32 lbl_8029C370[];
extern u32 lbl_8029C37C[];
extern ProcWord lbl_8029C388[];
static void tu_pool_lbl_8028023C(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
}
typedef struct {
  void *VT;
  u8 PAD4[0x8c];
  u8 TABS[1];
} GridObject;
GridObject *ShopGridDestroy(GridObject *GRID, s16 FLAGS);
typedef struct GridFrame {
  u8 PAD0[0xa];
  s16 LEFT;
  s16 TOP;
  s16 RIGHT;
  s16 BOTTOM;
  s16 CLIENT_LEFT;
  s16 CLIENT_TOP;
  s16 CLIENT_RIGHT;
  s16 CLIENT_BOTTOM;
  u8 PAD1A[8];
  s16 LAYER;
  u8 PAD24[0x24];
  struct GridFrame *SCROLLBAR;
} GridFrame;
void ItemListLayOut(GridFrame *GRID);
void ShopGridSelectTabNop(void);
s32 ShopGridSelectedTab(void);
void ShopGridRestoreTabNop(void);
#pragma push
PORT_C_END
#pragma cplusplus on
struct GridWithTabs;
extern "C" {
void ShopGridTabOf(GridWithTabs *GRID);
}
#pragma pop
PORT_C_BEGIN
#pragma push
PORT_C_END
#pragma cplusplus on
struct It_8014304C;
struct InsertList;
struct Val;
extern "C" {
void ItemListInsertEntry(It_8014304C *INSERTED, InsertList *LIST, It_8014304C POSITION, const Val &ENTRY);
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemListPageFlipSlideIn */
/* tu file ItemListPageFlipChangeTab */
/* tu file ItemListPageFlipSlideOut */
/* tu file ItemListPageFlipInit */
/* tu file ItemListPageFlipEnd */
/* tu file ShopGridDrawFrame */
/* tu file ShopGridDrawRowPanel */
/* tu file ShopGridDrawItem */
/* tu file SecondhandGridDrawItem */
// pointers to member functions. the first is ListClear, the others are slots 4, 5 and 7 of a window by their offset
#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029C358[3] = {(void *)0x00000000, (void *)0xFFFFFFFF, (void *)&ListClear};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") u32 lbl_8029C364[3] = {0x00000000, 0x00000018, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") u32 lbl_8029C370[3] = {0x00000000, 0x0000001C, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") u32 lbl_8029C37C[3] = {0x00000000, 0x00000024, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
// turns a page: the old one slides out, the tab changes, the new one slides in
PORT_SECTION(".data") ProcWord lbl_8029C388[14] = {0x00002003, (ProcWord)"ItemListPageFlipProc", 0x00002004, (ProcWord)&ItemListPageFlipEnd, 0x0000100A, 0x0000200F, (ProcWord)&ItemListPageFlipInit, 0x0000201A, (ProcWord)&ItemListPageFlipSlideOut, 0x0000200F, (ProcWord)&ItemListPageFlipChangeTab, 0x0000201A, (ProcWord)&ItemListPageFlipSlideIn, 0x00000000};
#pragma pop

/* tu file ItemListTabOf */
/* tu file ItemListInput */
/* tu file ItemListMoveCursor */
/* tu file ItemListDrawCursor */
/* tu file ItemListDraw */
/* tu file ItemListDrawFrame */
/* tu file ItemListDrawRowPanel */
/* tu file ItemListDrawItem */
/* tu file ItemListCanPick */
/* tu file ItemListSort */
/* tu file ItemListFindRow */
/* tu file ItemListRemove */
/* tu file ItemListRefreshUnit */
/* tu file ItemListAdd */
/* tu file ItemListSelected */
/* tu file ItemListClear */
/* tu file ItemListCursorPosition */
/* tu file ItemListSelectedRow */
/* tu file ItemListClampSelection */
/* tu file ItemListSelect */
/* tu file ItemListPageFlip */
/* tu file ItemTabsInput */
/* tu file ItemTabsMoveCursor */
/* tu file ItemTabsDrawArrows */
/* tu file ItemTabsDraw */
/* tu file ItemTabIconDraw */
#pragma push
#pragma push
#pragma force_active on
// the icon of each ItemTab in window/icon.tpl, counted from 1
const u32 lbl_80280210[11] = {0x00000010, 0x00000011, 0x00000012, 0x00000013, 0x00000015, 0x00000017, 0x00000016, 0x00000018, 0x00000014, 0x0000001A, 0x00000019};
#pragma pop
static f32 tu_seed_leading_float(void) { return 1.5f; }
extern const f32 lbl_80378AF0;
extern const f32 lbl_80378AF4;
extern const f32 lbl_80378AF8;
extern const f32 lbl_80378AFC;
extern const f32 lbl_80378B00;
extern const f32 lbl_80378B04;
extern const f32 lbl_80378B08;
extern const f32 lbl_80378B0C;
s32 ItemListCanPick(void *GRID, sptr ITEM);

/* tu file ItemListPageFlipSlideIn */
#pragma push
PORT_C_END
#pragma cplusplus on
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/bases/bases_help_window.h"

#include "game/list_link.h"
#ifdef __MWERKS__
#include "game/bases/item_grid_native.h"
#include "game/bases/skill_scroll_bar.h"
#endif

#ifndef __MWERKS__
static Ctor8017B60C *page_flip_grid(ItemListPageFlipProc *PROC) {
  LinkList &LIST = PROC->W.CHILDREN.LIST;
  if (LIST.COUNT == 0) return NULL;
  return static_cast<Ctor8017B60C *>(reinterpret_cast<LinkPtr *>(LIST.END.PREV)->VAL);
}

static void page_flip_slide(ItemListPageFlipProc *PROC, bool ENTERING) {
  Ctor8017B60C *GRID = page_flip_grid(PROC);
  if (GRID == NULL || PROC->W.FRAME >= GRID->MOVE_TICKS) {
    ProcWake(process_of(PROC));
    return;
  }
  const s16 WIDTH = GRID->CLIENT_RIGHT - GRID->CLIENT_LEFT;
  const s16 HEIGHT = GRID->CLIENT_BOTTOM - GRID->CLIENT_TOP;
  const s32 DIRECTION = PROC->W.DIRECTION;
  const s16 X = DIRECTION == FLIP_FROM_RIGHT ? WIDTH : DIRECTION == FLIP_FROM_LEFT ? -WIDTH : 0;
  const s16 Y = DIRECTION == FLIP_FROM_BELOW ? HEIGHT : DIRECTION == FLIP_FROM_ABOVE ? -HEIGHT : 0;
  const s16 FRAME = ++PROC->W.FRAME;
  const s16 DURATION = GRID->MOVE_TICKS;
  GRID->SLIDE_X = ENTERING ? Ease(5, X, lbl_80378AF4, FRAME, DURATION)
                       : Ease(2, lbl_80378AF4, -X, FRAME, DURATION);
  GRID->SLIDE_Y = ENTERING ? Ease(5, Y, lbl_80378AF4, FRAME, DURATION)
                       : Ease(2, lbl_80378AF4, -Y, FRAME, DURATION);
}
#endif

// the grid whose page is turned
static inline Ctor8017B60C *flipped_grid(ItemListPageFlipProc *PROC) {
  return PROC->W.CHILDREN.LIST.COUNT != 0 ? (Ctor8017B60C *)((LinkPtr *)PROC->W.CHILDREN.LIST.END.PREV)->VAL : 0;
}

static inline s16 ticks_of(Ctor8017B60C *GRID) {
  s16 TICKS = GRID->MOVE_TICKS + 0;
  return TICKS;
}

static inline s16 width_of(Ctor8017B60C *GRID) {
  return GRID->CLIENT_RIGHT - GRID->CLIENT_LEFT;
}

static inline s16 height_of(Ctor8017B60C *GRID) {
  return GRID->CLIENT_BOTTOM - GRID->CLIENT_TOP;
}

static inline void slide_from(ItemListPageFlipProc *PROC, Ctor8017B60C *GRID, s32 FROM_X, s32 FROM_Y, s16 TICKS) {
  s16 X;
  s16 Y;

  if (PROC->W.FRAME >= TICKS) {
    ProcWake((Proc802B0BB8 *)PROC);
    return;
  }
  PROC->W.FRAME++;
  X = Ease(5, (s16)FROM_X, lbl_80378AF4, PROC->W.FRAME, TICKS);
  Y = Ease(5, (s16)FROM_Y, lbl_80378AF4, PROC->W.FRAME, TICKS);
  GRID->SLIDE_X = X;
  GRID->SLIDE_Y = Y;
}

static inline void slide_in(ItemListPageFlipProc *PROC, Ctor8017B60C *GRID, s16 TICKS) {
  s32 FROM_X;
  s32 FROM_Y;
  FROM_X = 0;
  FROM_Y = 0;
  switch (PROC->W.DIRECTION) {
  case FLIP_FROM_RIGHT:
    FROM_X = width_of(flipped_grid(PROC));
    break;
  case FLIP_FROM_LEFT:
    FROM_X = -width_of(flipped_grid(PROC));
    break;
  case FLIP_FROM_BELOW:
    FROM_Y = height_of(flipped_grid(PROC));
    break;
  case FLIP_FROM_ABOVE:
    FROM_Y = -height_of(flipped_grid(PROC));
    break;
  }
  slide_from(PROC, GRID, FROM_X, FROM_Y, TICKS);
}
#pragma opt_propagation off
#pragma force_active on
// the last step of a page flip, the new page slides in
extern "C" void ItemListPageFlipSlideIn(ItemListPageFlipProc *PROC) {
#ifdef __MWERKS__
  Ctor8017B60C *GRID;
  s16 TICKS;

  GRID = flipped_grid(PROC);
  TICKS = ticks_of(flipped_grid(PROC));
  slide_in(PROC, GRID, TICKS);
#else
  page_flip_slide(PROC, true);
#endif
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemListPageFlipChangeTab */
#pragma push
PORT_C_END
#pragma cplusplus on

typedef LinkVal<ItemSlot *> ItemNode;
typedef LinkValHead<ItemSlot *> ItemTabList;

static inline ItemNode *entry_at(ItemNode *NODE, s32 STEPS) {
  s16 LEFT = STEPS;
  if (LEFT >= 0) {
    while (LEFT > 0) {
      NODE = NODE->NEXT;
      LEFT--;
    }
    return NODE;
  }
  while (LEFT < 0) {
    NODE = NODE->PREV;
    LEFT++;
  }
  return NODE;
}

#ifdef __MWERKS__
static inline ItemSlot **selected_item(Ctor8017B60C *GRID) {
  s32 TAB = GRID->selected_tab();
  s16 *SELECTION = &GRID->SELECTIONS[TAB];
  ItemTabList *LIST = (ItemTabList *)&GRID->LISTS[TAB];
  if (LIST->COUNT == 0) {
    return 0;
  }
  return &entry_at(LIST->NEXT, *SELECTION)->VAL;
}

static inline void show_help(ItemSlot *ITEM, Pt8014071C POSITION) {
  HelpGoToItem(&lbl_8033AD68, ITEM, (f32)POSITION.X, (f32)POSITION.Y);
}
#endif

#pragma force_active on
// between the two halves of a page flip: the grid has the new page now, and an open help window tells about its item
#ifdef __MWERKS__
extern "C" void ItemListPageFlipChangeTab(ItemListPageFlipProc *PROC) {
  ItemSlot **ITEM;

  PROC->W.FRAME = 0;
  flipped_grid(PROC)->select_tab(PROC->W.PAGE);
  if ((u8)HelpIsOpen(&lbl_8033AD68)) {
    ITEM = selected_item(flipped_grid(PROC));
    if (ITEM != 0) {
      show_help(*ITEM, (const Pt8014071C &)flipped_grid(PROC)->selection_position());
      return;
    }
    HelpClose(&lbl_8033AD68);
  }
}
#else
extern "C" void ItemListPageFlipChangeTab(ItemListPageFlipProc *PROC) {
  Ctor8017B60C *GRID = page_flip_grid(PROC);
  PROC->W.FRAME = 0;
  if (GRID == NULL) return;
  GRID->select_tab(PROC->W.PAGE);
  if ((u8)HelpIsOpen(&lbl_8033AD68)) {
    ItemGridEntry *ENTRY = GRID->selection();
    if (ENTRY != NULL) {
      const CtorSize POSITION = GRID->selection_position();
      HelpGoToItem(&lbl_8033AD68, ENTRY->ITEM, POSITION.x, POSITION.y);
    } else {
      HelpClose(&lbl_8033AD68);
    }
  }
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file ItemListPageFlipSlideOut */
#pragma push
// this one is compiled as c, so it has its own record of the grid
typedef struct GridWindow {
  u8 PAD0[0x12];
  s16 CLIENT_LEFT, CLIENT_TOP, CLIENT_RIGHT, CLIENT_BOTTOM;
  u8 PAD1A[0x24 - 0x1A];
  s16 TICKS;
  u8 PAD26[0x8C - 0x26];
  s16 SLIDE_X, SLIDE_Y;
} GridWindow;

static inline GridWindow *leaving_grid(ItemListPageFlipProc *PROC) {
  if (PROC->W.CHILDREN.LIST.COUNT) {
    return (GridWindow *)((LinkPtr *)PROC->W.CHILDREN.LIST.END.PREV)->VAL;
  }
  return NULL;
}

static inline s16 grid_width(GridWindow *GRID) {
  return GRID->CLIENT_RIGHT - GRID->CLIENT_LEFT;
}
static inline s16 grid_height(GridWindow *GRID) {
  return GRID->CLIENT_BOTTOM - GRID->CLIENT_TOP;
}

#pragma force_active on
// the first step of a page flip, the old page slides out
void ItemListPageFlipSlideOut(ItemListPageFlipProc *PROC) {
#ifdef __MWERKS__
  s16 X;
  s16 Y;
  // two locals would not share their zero with the NULL of the inline
  struct { s32 X; s32 Y; } END;
  s16 TICKS;
  GridWindow *GRID;
  GRID = leaving_grid(PROC);
  TICKS = leaving_grid(PROC)->TICKS + 0;
  END.X = 0;
  END.Y = 0;
  switch (PROC->W.DIRECTION) {
  case FLIP_FROM_RIGHT:
    END.X = -grid_width(leaving_grid(PROC));
    break;
  case FLIP_FROM_LEFT:
    END.X = grid_width(leaving_grid(PROC));
    break;
  case FLIP_FROM_BELOW:
    END.Y = -grid_height(leaving_grid(PROC));
    break;
  case FLIP_FROM_ABOVE:
    END.Y = grid_height(leaving_grid(PROC));
    break;
  }
  if (PROC->W.FRAME >= TICKS) {
    ProcWake((Proc802B0BB8 *)PROC);
    return;
  }
  PROC->W.FRAME++;
  X = Ease(2, lbl_80378AF4, (s16)END.X, PROC->W.FRAME, TICKS);
  Y = Ease(2, lbl_80378AF4, (s16)END.Y, PROC->W.FRAME, TICKS);
  GRID->SLIDE_X = X;
  GRID->SLIDE_Y = Y;
#else
  page_flip_slide(PROC, false);
#endif
}
#pragma pop

/* tu file ItemListPageFlipInit */
#pragma push
#pragma force_active on
void ItemListPageFlipInit(void *PROC) {
    ((ItemListPageFlipProc *)PROC)->W.FRAME = 0;
}
#pragma pop

/* tu file ItemListPageFlipEnd */
#pragma push
void *WindowListDestroy(void *PROCESS, s16 FLAGS);

#pragma force_active on
// a page flip is over
void ItemListPageFlipEnd(void *PROC) {
#ifdef __MWERKS__
    Win8017B60C *GRID;

    if ((u32) ((BasesListProc *)PROC)->W.LIST.COUNT != 0U) {
        GRID = (Win8017B60C *)((LinkPtr *)((BasesListProc *)PROC)->W.LIST.END.PREV)->VAL;
    } else {
        GRID = NULL;
    }
    GRID->F8C = 0;
    GRID->F8E = 0;
    if (PROC != NULL) {
        WindowListDestroy(PROC, 0);
    }
#else
  if (PROC != NULL) {
    Ctor8017B60C *GRID = page_flip_grid(static_cast<ItemListPageFlipProc *>(PROC));
    if (GRID != NULL) {
      GRID->SLIDE_X = 0;
      GRID->SLIDE_Y = 0;
    }
    WindowListDestroy(PROC, 0);
  }
#endif
}
#pragma pop

/* tu file ShopGridDrawFrame */
#pragma push
PORT_C_END
#pragma cplusplus on
#include "game/menu/ui_constructors.h"

#pragma force_active on
extern "C" {
// the panel behind the item grid of the shops
void ShopGridDrawFrame(V8029C298 *GRID, BasesListProc *OWNER) {
  GRID->V2(OWNER);
  ShopFrameDraw(0, 0, GRID->RIGHT - GRID->LEFT, GRID->BOTTOM - GRID->TOP, 0xe6, 0x10);
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ShopGridDrawRowPanel */
#pragma push
void DrawMenuGlow(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LOW_ALPHA, s32 HIGH_ALPHA, s32 PULSES);

#pragma force_active on
// the light panel behind the selected row, it pulses while the grid takes the input
void ShopGridDrawRowPanel(void *GRID, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s32 FOCUS) {
  DrawMenuGlow(X + (WIDTH >> 1), Y + (HEIGHT >> 1), WIDTH, 0x17, 0x19, 0x4c, FOCUS);
}
#pragma pop

/* tu file ShopGridDrawItem */
#pragma push
#ifdef __MWERKS__
void DrawItemToBuy(s32 ITEM, s32 ACTIVE, s16 X, s16 Y, f32 SCALE);
#endif

#pragma force_active on
// a row of the shop: the item with what it costs
void ShopGridDrawItem(void *GRID, s32 X, s32 Y, s32 Z, s32 *ITEM, s32 ACTIVE) {
#ifdef __MWERKS__
  DrawItemToBuy(*ITEM, ACTIVE, X, Y, ((const ShopItemGridNative *)GRID)->SCALE);
#else
  static_cast<ShopItemGridWindow *>(GRID)->draw_item(*reinterpret_cast<ItemSlot **>(ITEM), ACTIVE, X, Y);
#endif
}
#pragma pop

/* tu file SecondhandGridDrawItem */
#pragma push
#ifdef __MWERKS__
void DrawItemToSell(s32 ITEM, s32 ACTIVE, s16 X, s16 Y);
#endif

#pragma force_active on
// a row of the secondhand shop: the item with what it brings
void SecondhandGridDrawItem(s32 GRID, s32 X, s32 Y, s32 Z, s32 *ITEM, s32 ACTIVE) {
#ifdef __MWERKS__
  DrawItemToSell(*ITEM, ACTIVE, X, Y);
#else
  DrawItemToSell(*reinterpret_cast<ItemSlot **>(ITEM), ACTIVE, X, Y);
#endif
}
#pragma pop

/* tu file ItemListTabOf */
#pragma push
#include "game/menu/window_slots.h"

#pragma push
#pragma force_active on

#pragma push
PORT_C_END
#pragma cplusplus on
extern "C" void ItemListDraw(Ctor8017B60C *GRID, BasesListProc *OWNER);
extern "C" void ItemListDrawCursor(Ctor8017B60C *GRID, BasesListProc *OWNER);
extern "C" void ItemListMoveCursor(Ctor8017B60C *GRID);
extern "C" void ItemListInput(Ctor8017B60C *GRID, s32 OWNER);
#ifdef __MWERKS__
extern "C" void ItemListCursorPosition(Pt8014071C *OUT, const Ctor8017B60C *GRID);
#endif
extern "C" s32 ItemListCanPick(void *GRID, sptr ITEM);
extern "C" void ItemListPageFlip(Ctor8017B60C *GRID, Proc802B0BB8 *OWNER, s32 PAGE, s32 DIRECTION);
#pragma pop
PORT_C_BEGIN
#ifdef __MWERKS__
PORT_SECTION(".data") void * lbl_8029C3C0[21] = {(void *)0x00000000, (void *)0x00000000, (void *)&ShopGridDestroy, (void *)&WindowFindChild, (void *)&WindowSetOrigin, (void *)&WindowSetClientOrigin, (void *)&ItemListDraw, (void *)&ItemListDrawCursor, (void *)&ItemListMoveCursor, (void *)&ItemListInput, (void *)&ItemListLayOut, (void *)&ShopGridSelectTabNop, (void *)&ShopGridSelectedTab, (void *)&ShopGridRestoreTabNop, (void *)&ShopGridTabOf, (void *)&ItemListCursorPosition, (void *)&ItemListCanPick, (void *)&ShopGridDrawItem, (void *)&ShopGridDrawRowPanel, (void *)&ShopGridDrawFrame, (void *)&ItemListPageFlip};
#endif
#pragma pop

/* tu file ItemListTabOf */
#pragma push
#include "game/item/item_record.h"
#include "game/item/item_ids.h"

static inline u8 kind_of(ItemSlot *SLOT) {
  if (SLOT->ITEM) {
    return SLOT->ITEM->TYPE;
  }
  return ITEM_KIND_NONE;
}

#pragma force_active on
// the tab an item belongs to
s32 ItemListTabOf(void *GRID, ItemSlot *SLOT) {
  s32 TAB = ITEM_TAB_NONE;
  switch (kind_of(SLOT)) {
  case ITEM_KIND_SWORD:
  case ITEM_KIND_KNIFE:
    TAB = ITEM_TAB_SWORDS;
    break;
  case ITEM_KIND_LANCE:
    TAB = ITEM_TAB_LANCES;
    break;
  case ITEM_KIND_AXE:
    TAB = ITEM_TAB_AXES;
    break;
  case ITEM_KIND_BOW:
    TAB = ITEM_TAB_BOWS;
    break;
  case ITEM_KIND_FLAME:
    TAB = ITEM_TAB_FIRE;
    break;
  case ITEM_KIND_THUNDER:
    TAB = ITEM_TAB_THUNDER;
    break;
  case ITEM_KIND_WIND:
    TAB = ITEM_TAB_WIND;
    break;
  case ITEM_KIND_ROD:
    // light magic counts as a staff that attacks
    if (*ItemGetFlags(SLOT) & (ITEM_WEAPON | ITEM_MAGIC)) {
      TAB = ITEM_TAB_LIGHT;
    } else {
      TAB = ITEM_TAB_STAVES;
    }
    break;
  case ITEM_KIND_ACC:
    TAB = ITEM_TAB_ACCESSORIES;
    break;
  case ITEM_KIND_ITEM:
    TAB = ITEM_TAB_ITEMS;
    break;
  case ITEM_KIND_FANG:
    TAB = ITEM_TAB_NONE;
    break;
  case ITEM_KIND_NONE:
    break;
  }
  return TAB;
}
#pragma pop
#pragma pop

/* tu file ItemListInput */
#pragma push
PORT_C_END
#pragma cplusplus on

#include "game/menu/vslots8.h"

typedef LinkVal<VSlots8 *> ChildNode;

// slot 7 of a window
extern u32 lbl_8029C37C[];

template <class F> inline F for_each_node(ChildNode *FIRST, ChildNode *LAST, F ACTION) {
  for (; FIRST != LAST; FIRST = FIRST->NEXT) {
    ACTION.operator()(FIRST->VAL);
  }
  return ACTION;
}

#pragma force_active on
// input: the grid itself, then the windows in it
#ifdef __MWERKS__
extern "C" void ItemListInput(Ctor8017B60C *GRID, s32 OWNER) {
  GRID->V6();
  Binder INPUT((*(const ItemFn (*))&(*(const ItemFn (*))&lbl_8029C37C)), OWNER);
  ChildNode *END = (ChildNode *)&((LinkList *)GRID->F3C)->END;
  for_each_node(END->NEXT, END, INPUT);
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file ItemListMoveCursor */
#pragma push
PORT_C_END
#pragma cplusplus on

// the first visible row and the selection of one tab, seen from the start of the grid moved on by the tabs before it
struct TabRows {
  u8 PAD0[0x4E];
  s16 FIRST;
  u8 PAD50[0x14];
  s16 SELECTION;
};

// while an event plays the pad belongs to its script
static inline u8 event_has_input(void) {
  u8 HAS = 0;
  if ((lbl_803753B0 & 0x10) && !(lbl_803753B0 & 0x20)) {
    HAS = 1;
  }
  return HAS;
}

static inline void move_selection(Ctor8017B60C *GRID, TabRows *ROWS, s16 COUNT, s16 VISIBLE) {
  s16 BEFORE;
  s32 PRESSED;
  s32 REPEATED;
  s32 LAST;

  if (!event_has_input()) {
    BEFORE = ROWS->SELECTION;
    PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
    REPEATED = PLAYER_PAD->trig;
    // not while the list still scrolls
    if ((s16)GRID->SCROLL_LEFT == 0) {
      if (REPEATED & PAD_ANY_UP) {
        if (BEFORE == 0) {
          // around to the other end only with a new press
          if (REPEATED == PRESSED) {
            ROWS->SELECTION = COUNT - 1;
            ROWS->FIRST = COUNT > VISIBLE ? COUNT - VISIBLE : 0;
          }
        } else {
          ROWS->SELECTION = BEFORE - 1;
          // one row stays visible above the selection
          if (ROWS->SELECTION > 0 && ROWS->SELECTION - ROWS->FIRST == 0) {
            ROWS->FIRST--;
            GRID->SCROLL_LEFT = lbl_80378AFC;
          }
        }
        if (BEFORE != ROWS->SELECTION) {
          SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 0x64);
        }
      } else if (REPEATED & PAD_ANY_DOWN) {
        LAST = COUNT - 1;
        if (BEFORE == LAST) {
          if (REPEATED == PRESSED) {
            ROWS->SELECTION = 0;
            ROWS->FIRST = 0;
          }
        } else {
          ROWS->SELECTION = BEFORE + 1;
          // and one below it
          if (ROWS->SELECTION < LAST && VISIBLE - 1 == ROWS->SELECTION - ROWS->FIRST) {
            ROWS->FIRST++;
            GRID->SCROLL_LEFT = lbl_80378B00;
          }
        }
        if (BEFORE != ROWS->SELECTION) {
          SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 0x64);
        }
      }
    }
  }
}

#pragma force_active on
// moves the selection up and down and scrolls the bar along
extern "C" void ItemListMoveCursor(Ctor8017B60C *GRID) {
#ifdef __MWERKS__
  s32 TAB;
  s16 COUNT;
  TabRows *ROWS;
  u32 *SIZE;

  TAB = GRID->selected_tab();
  ROWS = (TabRows *)((s16 *)GRID + TAB);
  SIZE = &GRID->LISTS[TAB].COUNT;
  COUNT = *SIZE;
  if (COUNT == 0) {
    ROWS->FIRST = 0;
    ROWS->SELECTION = 0;
    return;
  }
  move_selection(GRID, ROWS, COUNT, GRID->VISIBLE_ROWS + 0);
  ScrollBarMove(GRID->SCROLLBAR, (ROWS->FIRST << 5) - (s32)GRID->SCROLL_LEFT);
#else
  GRID->V6();
#endif
}
#pragma pop
#ifndef __MWERKS__
void Ctor8017B60C::V6() {
  const s32 TAB = selected_tab();
  s16 &TOP = SCROLL_ROWS[TAB];
  s16 &INDEX = SELECTIONS[TAB];
  const s16 COUNT = LISTS[TAB].COUNT;
  if (COUNT == 0) {
    TOP = INDEX = 0;
    return;
  }
  if (!event_has_input() && (s16)SCROLL_LEFT == 0) {
    const s16 OLD = INDEX;
    const u32 TRIGGER = PLAYER_PAD->trig;
    const u32 PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
    if (TRIGGER & PAD_ANY_UP) {
      if (INDEX > 0) {
        INDEX--;
        if (INDEX > 0 && INDEX == TOP) {
          TOP--;
          SCROLL_LEFT = lbl_80378AFC;
        }
      } else if (TRIGGER == PRESSED) {
        INDEX = COUNT - 1;
        TOP = COUNT > VISIBLE_ROWS ? COUNT - VISIBLE_ROWS : 0;
      }
    } else if (TRIGGER & PAD_ANY_DOWN) {
      if (INDEX < COUNT - 1) {
        INDEX++;
        if (INDEX < COUNT - 1 && VISIBLE_ROWS - 1 == INDEX - TOP) {
          TOP++;
          SCROLL_LEFT = lbl_80378B00;
        }
      } else if (TRIGGER == PRESSED) {
        TOP = INDEX = 0;
      }
    }
    if (INDEX != OLD) SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 100);
  }
  if (SCROLLBAR != NULL) SCROLLBAR->move(TOP * 32 - (s16)SCROLL_LEFT);
}

void Ctor8017B60C::input_with_flags(s32 FLAGS) {
  V6();
  port_apply_window_action(ELEMENTS, WindowInputAction(FLAGS));
}

void Ctor8017B60C::input_with_context(BasesListProc *CONTEXT) {
  typedef WindowMemberAction<BasesListProc *, &V8029C298::input_with_context> Input;
  V6();
  port_apply_window_action(ELEMENTS, Input(CONTEXT));
}
#endif
PORT_C_BEGIN

/* tu file ItemListDrawCursor */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on

struct ChildWindow {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5(void *OWNER);
};

typedef LinkVal<ChildWindow *> DrawNode;
typedef void (ChildWindow::*DrawSlot)(void *OWNER);

// slot 5 of a window
extern u32 lbl_8029C370[];

struct DrawTop {
  DrawSlot SLOT;
  void *OWNER;
  DrawTop(DrawSlot CALLED, void *PROCESS) : SLOT(CALLED), OWNER(PROCESS) {}
  void operator()(ChildWindow *WINDOW) const { (WINDOW->*SLOT)(OWNER); }
};

template <class F> inline F for_each_node(DrawNode *FIRST, DrawNode *LAST, F ACTION) {
  for (; FIRST != LAST; FIRST = FIRST->NEXT) {
    ACTION.operator()(FIRST->VAL);
  }
  return ACTION;
}

extern "C" {
void Gfx2DStateBrightness(u8 BRIGHTNESS);
void Gfx2DStateMoveDepth(f32 DEPTH);
void Gfx2DStateEnd(void);
void Gfx2DStateBegin(void);
#ifdef __MWERKS__
void DrawMovingHand(s32 X, s32 Y, s32 MOVES);
#else
void DrawMovingHand(s32 X, s32 Y, u8 MOVES);
#endif
}

#ifdef __MWERKS__
static inline u8 takes_input(BasesListProc *OWNER) {
  u8 TAKES = 0;
  if (PROC_OF(OWNER)->HOLD == 0 && PROC_OF(OWNER)->FREEZE == 0) TAKES = 1;
  return TAKES;
}
static inline void *top_window(BasesListProc *OWNER) {
  return OWNER->W.LIST.COUNT ? ((LinkPtr *)OWNER->W.LIST.END.PREV)->VAL : 0;
}
// the input goes to the window on top while the process itself takes any
static inline s32 has_focus(BasesListProc *OWNER, void *WINDOW) {
  s32 HAS = 0;
  if (takes_input(OWNER) && top_window(OWNER) == WINDOW) HAS = 1;
  return HAS;
}
#endif
#pragma force_active on
// draws what goes on top of the rows: the cursor, which follows the selection by half the way each tick, the light
// panel behind the selected row, and a second, dark cursor at the row F7A
#ifdef __MWERKS__
extern "C" void ItemListDrawCursor(Ctor8017B60C *GRID, BasesListProc *OWNER) {
  s16 X;
  s32 FOCUS;
  TabRows *ROWS;
  s16 COUNT;
  s16 Y;
  s32 TAB;
  u32 *SIZE;

  {
    DrawTop DRAW((*(const DrawSlot (*))&(*(const DrawSlot (*))&lbl_8029C370)), OWNER);
    DrawNode *END = (DrawNode *)&((LinkList *)GRID->F3C)->END;
    for_each_node(END->NEXT, END, DRAW);
  }
  GRID->V3(OWNER);
  TAB = GRID->selected_tab();
  ROWS = (TabRows *)((s16 *)GRID + TAB);
  SIZE = &GRID->LISTS[TAB].COUNT;
  COUNT = *SIZE;
  if (COUNT == 0) {
    ROWS->FIRST = 0;
    ROWS->SELECTION = 0;
  }
  { s32 ROW = (s16)(ROWS->SELECTION - ROWS->FIRST); Y = (ROW << 5) + GRID->ITEMS_Y; }
  X = GRID->ITEMS_X + 0;
  if (GRID->CURSOR_X < 0 || GRID->CURSOR_Y < 0) {
    GRID->CURSOR_X = X;
    GRID->CURSOR_Y = Y;
  } else {
    GRID->CURSOR_X = (GRID->CURSOR_X + X + 1) >> 1;
    GRID->CURSOR_Y = (GRID->CURSOR_Y + Y + 1) >> 1;
  }
  if (GRID->SHOW_CURSOR) {
    FOCUS = has_focus(OWNER, GRID);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(lbl_80378B04);
    Gfx2DStateEnd();
    DrawMovingHand(GRID->CURSOR_X, GRID->CURSOR_Y + (s16)((0x20 - TextLineHeight(-1, lbl_80378AF0)) >> 1), FOCUS);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(lbl_80378AF0);
    Gfx2DStateEnd();
    GRID->draw_selected_row(0, Y, GRID->CLIENT_RIGHT - GRID->CLIENT_LEFT, 0x20, FOCUS);
  }
  if (COUNT != 0 && GRID->SHOW_MARKED) {
    s16 MARKED_Y;
    s16 LINE_Y;
    GRID->V3(OWNER);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(lbl_80378B08);
    Gfx2DStateEnd();
    { s32 ROW = (s16)(GRID->MARKED_ROW - ROWS->FIRST); MARKED_Y = (ROW << 5) + GRID->ITEMS_Y; }
    LINE_Y = (0x20 - TextLineHeight(-1, lbl_80378AF0)) >> 1;
    Gfx2DStateBegin();
    Gfx2DStateBrightness(0x40);
    Gfx2DStateEnd();
    DrawMovingHand(X, MARKED_Y + LINE_Y, 0);
  }
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file ItemListDraw */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on

#include "game/menu/window_record_view.h"
struct Val {
  ItemSlot *ITEM;
  Unit802BB9C4 *UNIT;
};
PORT_LAYOUT(ItemGridValueLayout, sizeof(Val) == 8 && PORT_OFFSET(Val, UNIT) == 4)
struct EntryNode {
  EntryNode *PREV;
  EntryNode *NEXT;
  Val DATA;
};
struct EntryList {
  u32 COUNT;
  EntryNode *LAST;
  EntryNode *FIRST;
};
struct DrawnWindow {
  void run(BasesListProc *OWNER);
};
typedef LinkVal<DrawnWindow *> DrawnNode;

typedef void (DrawnWindow::*WindowSlot)(BasesListProc *OWNER);
struct CallSlot {
  WindowSlot SLOT;
  CallSlot(WindowSlot CALLED) : SLOT(CALLED) {}
  void operator()(DrawnWindow *WINDOW, BasesListProc *OWNER) const { (WINDOW->*SLOT)(OWNER); }
};
struct CallWithOwner {
  CallSlot CALL;
  BasesListProc *OWNER;
  CallWithOwner(const CallSlot &CALLED, BasesListProc *const &PROCESS) : CALL(CALLED), OWNER(PROCESS) {}
  void operator()(DrawnWindow *const &WINDOW) const { CALL(WINDOW, OWNER); }
};
inline CallSlot call_slot(WindowSlot SLOT) { return CallSlot(SLOT); }
inline CallWithOwner with_owner(const CallSlot &CALL, BasesListProc *const &OWNER) { return CallWithOwner(CALL, OWNER); }

extern "C" {
void Gfx2DStateSetCall(sptr ACTION, void *ARGUMENT);
void Gfx2DCallSetClip(void *UNUSED, void *CLIP);
void Gfx2DStateClearCall(void);
void Gfx2DStateTexture(Gfx2DWords8 *TEXTURE, u16 FLAGS);
// slot 4 of a window
extern u32 lbl_8029C364[];

static inline void advance(EntryNode **NODE, s16 STEPS) {
  if (STEPS >= 0) {
    while (STEPS > 0) {
      *NODE = (*NODE)->NEXT;
      STEPS--;
    }
    return;
  }
  while (STEPS < 0) {
    *NODE = (*NODE)->PREV;
    STEPS++;
  }
}

// a portrait looks to the middle of the screen
static inline void turn_face(FaceProc *FACE, s16 X) {
  s16 RIGHT = X < 0x130 ? 1 : 0;
  FACE->W.FLAGS &= ~1;
  FACE->W.FLAGS |= (u16)RIGHT;
}

static inline void for_each_window(DrawnNode *FIRST, DrawnNode *LAST, CallWithOwner ACTION) {
  for (; FIRST != LAST; FIRST = FIRST->NEXT) {
    ACTION(FIRST->VAL);
  }
}

#ifdef __MWERKS__
static inline Val *entry_of(EntryList *LIST, s16 *SELECTION, EntryNode **NODE) {
  if (LIST->COUNT == 0) {
    return 0;
  }
  s32 INDEX = *SELECTION;
  *NODE = LIST->FIRST;
  advance(NODE, INDEX);
  return &(*NODE)->DATA;
}

static inline Val *selected_entry(Ctor8017B60C *GRID, s32 TAB, EntryNode **NODE) {
  s16 *SELECTION = &GRID->SELECTIONS[TAB];
  EntryList *LIST = (EntryList *)&GRID->LISTS[TAB];
  return entry_of(LIST, SELECTION, NODE);
}
#endif

// takes the scroll offset 8 closer to 0
static inline void settle(f32 *OFFSET, f32 VALUE) {
  if (VALUE < lbl_80378AF4) {
    if ((*(volatile f32 *)OFFSET += lbl_80378AF8) >= -__float_epsilon[0]) {
      *OFFSET = lbl_80378AF4;
    }
  } else if (VALUE > lbl_80378AF4) {
    if ((*(volatile f32 *)OFFSET -= lbl_80378AF8) <= __float_epsilon[0]) {
      *OFFSET = lbl_80378AF4;
    }
  }
}

#ifdef __MWERKS__
static inline void draw_children(Ctor8017B60C *GRID, DrawnNode *END, WindowSlot SLOT, BasesListProc *OWNER) {
  for_each_window((DrawnNode *)((LinkList *)GRID->F3C)->END.NEXT, END, with_owner(call_slot(SLOT), OWNER));
}

static inline s16 visible_rows(Ctor8017B60C *GRID) { return GRID->VISIBLE_ROWS; }
#endif
}

#pragma force_active on
extern "C" {
// draws the grid: its panel, the rows of the tab as far as they show, the portrait of the one who has the selected
// item, and the scroll bar
#ifdef __MWERKS__
void ItemListDraw(Ctor8017B60C *GRID, BasesListProc *OWNER) {
  s32 SCROLLED;
  s16 FIRST;
  EntryList *LIST;
  EntryNode *NODE;
  s16 ROWS;
  s16 ROW_X;
  s16 COUNT;
  s16 SIGN;
  s16 ROW_Y;
  s16 OFFSET;
  s16 i;
  s32 TAB;
  Win8029B91C *BAR;
  s16 END;
  Val *ENTRY;
  EntryNode *SELECTED;
  DrawnNode *CHILD_END;

  GRID->draw_panel(OWNER);
  GRID->V3(OWNER);
  {
    s16 HEIGHT = GRID->CLIENT_BOTTOM - GRID->CLIENT_TOP;
    s16 WIDTH = GRID->CLIENT_RIGHT - GRID->CLIENT_LEFT;
    GRID->CLIP_CORNER.X = 0;
    GRID->CLIP_CORNER.Y = 0;
    GRID->CLIP_END.X = WIDTH;
    GRID->CLIP_END.Y = HEIGHT;
  }
  WindowToScreen(window_record(GRID), &GRID->CLIP_CORNER, &GRID->CLIP_CORNER);
  WindowToScreen(window_record(GRID), &GRID->CLIP_END, &GRID->CLIP_END);
  TAB = GRID->selected_tab();
  ROWS = visible_rows(GRID) + 0;
  FIRST = GRID->SCROLL_ROWS[TAB];
  LIST = (EntryList *)&GRID->LISTS[TAB];
  COUNT = LIST->COUNT;
  Gfx2DStateBegin();
  Gfx2DStateSetCall((sptr)Gfx2DCallSetClip, &GRID->CLIP_CORNER);
  Gfx2DStateMoveDepth(lbl_80378B08);
  Gfx2DStateEnd();
  {
    f32 VALUE = GRID->SCROLL_LEFT;
    OFFSET = VALUE;
    settle(&GRID->SCROLL_LEFT, VALUE);
  }
  // while the list scrolls one more row shows, at the side it goes away to
  SIGN = OFFSET < 0 ? -1 : OFFSET > 0;
  if (SIGN > 0 && FIRST > 0) {
    FIRST--;
  }
  NODE = LIST->FIRST;
  advance(&NODE, FIRST);
  ROW_X = GRID->SLIDE_X + GRID->ITEMS_X;
  ROW_Y = GRID->ITEMS_Y + (GRID->SLIDE_Y + 4);
  i = -(SIGN > 0);
  END = SIGN < 0 ? ROWS + 1 : ROWS;
  SCROLLED = OFFSET;
  for (; i < END; i++) {
    if (i >= COUNT - FIRST) {
      break;
    }
    GRID->draw_item(ROW_X, SCROLLED + (ROW_Y + (i << 5)), -1, &NODE->DATA.ITEM, GRID->allow_item(&NODE->DATA.ITEM));
    NODE = NODE->NEXT;
  }

  ENTRY = selected_entry(GRID, GRID->selected_tab(), &SELECTED);
  if (ENTRY == 0) {
    char *TEXT = MessageGet("MESS_NOTHING");
    s32 WIDTH = (s16)(GRID->CLIENT_RIGHT - GRID->CLIENT_LEFT);
    s16 X = (WIDTH - TextWidth(TEXT, -1, lbl_80378AF0)) >> 1;
    Gfx2DStateBegin();
    Gfx2DStateTexture(0, 0x13);
    Gfx2DStateEnd();
    TextQueue(X + GRID->SLIDE_X, ROW_Y, 0, TEXT);
  }
  if (ENTRY != 0 && GRID->PORTRAIT != 0 && ENTRY->UNIT != 0) {
    s16 X = (GRID->SLIDE_X + (s16)(GRID->CLIENT_RIGHT - GRID->CLIENT_LEFT)) >> 1;
    s16 Y = GRID->SLIDE_Y + (s16)(GRID->CLIENT_BOTTOM - GRID->CLIENT_TOP);
    FaceProc *FACE;
    if (GRID->PORTRAIT == 1 || GRID->PORTRAIT == 2) {
      FACE = (FaceProc *)StillFaceOpen(UnitGetLargePortrait(ENTRY->UNIT), 0x100);
    } else {
      FACE = (FaceProc *)StillFaceOpen(UnitGetSmallPortrait(ENTRY->UNIT), 0x100);
    }
    turn_face(FACE, GRID->LEFT + ((s16)(GRID->RIGHT - GRID->LEFT) >> 1));
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(1.5f);
    Gfx2DStateEnd();
    if (GRID->PORTRAIT == 2) {
      Y += PORT_RD16(s16, FACE->W.INFO->LOWER);
    }
    StillFaceDraw(X, Y, 0x7F, FACE);
    StillFaceClose(FACE);
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
  {
    s16 TOP = GRID->SCROLL_ROWS[TAB];
    BAR = (Win8029B91C *)GRID->SCROLLBAR;
    s16 SCROLL = (TOP << 5) - SCROLLED;
    BAR->F3C = COUNT << 5;
    BAR->F3E = ROWS << 5;
    BAR->F40 = SCROLL;
  }
  CHILD_END = (DrawnNode *)&((LinkList *)GRID->F3C)->END;
  draw_children(GRID, CHILD_END, (*(WindowSlot (*))&(*(WindowSlot (*))&lbl_8029C364)), OWNER);
}
#endif
#pragma force_active off
}
#pragma pop
#ifndef __MWERKS__
extern "C" {
void DrawItem(ItemSlot *ITEM, u8 ACTIVE, s32 X, s32 Y);
void DrawItemToSell(ItemSlot *ITEM, s32 ACTIVE, s32 X, s32 Y);
void DrawItemToBuy(ItemSlot *ITEM, u8 ACTIVE, s32 X, s32 Y, f32 SCALE);
}

void Ctor8017B60C::draw_item(ItemSlot *ITEM, u8 ACTIVE, s16 X, s16 Y) {
  DrawItem(ITEM, ACTIVE, X, Y);
}

void SecondhandItemGridWindow::draw_item(ItemSlot *ITEM, u8 ACTIVE, s16 X, s16 Y) {
  DrawItemToSell(ITEM, ACTIVE, X, Y);
}

void ShopItemGridWindow::draw_item(ItemSlot *ITEM, u8 ACTIVE, s16 X, s16 Y) {
  DrawItemToBuy(ITEM, ACTIVE, X, Y, SCALE);
}

// slot 17 of the native tables: the panel behind the list, a darker one for the shop grid
extern "C" void ItemListDrawFrame(V8029C298 *GRID, BasesListProc *OWNER);
extern "C" void ShopGridDrawFrame(V8029C298 *GRID, BasesListProc *OWNER);

void Ctor8017B60C::draw_panel(BasesListProc *OWNER) {
  ItemListDrawFrame(this, OWNER);
}

void ShopItemGridWindow::draw_panel(BasesListProc *OWNER) {
  ShopGridDrawFrame(this, OWNER);
}

void Ctor8017B60C::V4(BasesListProc *CONTEXT) {
  draw_panel(CONTEXT);
  V3(CONTEXT);
  const s16 WIDTH = CLIENT_RIGHT - CLIENT_LEFT;
  const CtorSize TOP = client_position(CtorSize{0, 0});
  const CtorSize BOTTOM = client_position(CtorSize{WIDTH, (s16)(CLIENT_BOTTOM - CLIENT_TOP)});
  CLIP = Rect16{TOP.x, TOP.y, BOTTOM.x, BOTTOM.y};
  Gfx2DStateBegin();
  port_gfx2d_clip(&CLIP);
  Gfx2DStateMoveDepth(lbl_80378B08);
  Gfx2DStateEnd();

  const s32 TAB = selected_tab();
  const s16 OFFSET = SCROLL_LEFT;
  settle(&SCROLL_LEFT, SCROLL_LEFT);
  const s16 X = SLIDE_X + ITEMS_X;
  const s16 BASELINE = ITEMS_Y + SLIDE_Y + 4;
  const s32 FIRST = SCROLL_ROWS[TAB] - (OFFSET > 0 && SCROLL_ROWS[TAB] > 0);
  const s32 END = VISIBLE_ROWS + (OFFSET < 0);
  const Link *LINK = LISTS[TAB].END.NEXT;
  for (s32 i = 0; i < FIRST && LINK != &LISTS[TAB].END; i++) LINK = LINK->NEXT;
  for (s32 i = OFFSET > 0 ? -1 : 0; i < END && LINK != &LISTS[TAB].END; i++, LINK = LINK->NEXT) {
    const ItemGridEntry *ENTRY = static_cast<const ItemGridEntry *>(LINK);
    const u8 ACTIVE = ALLOWS == NULL || ALLOWS(&ENTRY->ITEM, CALLBACK_CONTEXT);
    draw_item(ENTRY->ITEM, ACTIVE, X, OFFSET + BASELINE + i * 32);
  }
  const ItemGridEntry *SELECTED = selection();
  if (SELECTED == NULL) {
    char *TEXT = MessageGet("MESS_NOTHING");
    if (TEXT != NULL) {
      Gfx2DStateBegin();
      Gfx2DStateTexture(0, 0x13);
      Gfx2DStateEnd();
      TextQueue(SLIDE_X + ((WIDTH - TextWidth(TEXT, -1, lbl_80378AF0)) >> 1), BASELINE, 0, TEXT);
    }
  } else if (PORTRAIT != 0 && SELECTED->UNIT != NULL) {
    Unit802BB9C4 *UNIT = SELECTED->UNIT;
    const char *NAME = PORTRAIT == 1 || PORTRAIT == 2 ? UnitGetLargePortrait(UNIT) : UnitGetSmallPortrait(UNIT);
    Proc802B0BB8 *PROCESS = StillFaceOpen(NAME, 0x100);
    if (PROCESS != NULL) {
      // the face process and sprite api both read the same process work area
      FaceWork &FACE = view_of<FaceProc>(PROCESS)->W;
      FACE.FLAGS = (FACE.FLAGS & ~1) | (LEFT + ((s16)(RIGHT - LEFT) >> 1) < 0x130);
      Gfx2DStateBegin();
      Gfx2DStateMoveDepth(1.5f);
      Gfx2DStateEnd();
      s16 Y = SLIDE_Y + (s16)(CLIENT_BOTTOM - CLIENT_TOP);
      if (PORTRAIT == 2) Y += PORT_RD16(s16, FACE.INFO->LOWER);
      StillFaceDraw((SLIDE_X + WIDTH) >> 1, Y, 0x7F, view_of<FaceProc>(PROCESS));
      StillFaceClose(view_of<FaceProc>(PROCESS));
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
  // the bar takes the scroll offset from before this frame's decay, as native does
  if (SCROLLBAR != NULL) SCROLLBAR->set_range(LISTS[TAB].COUNT * 32, VISIBLE_ROWS * 32, SCROLL_ROWS[TAB] * 32 - OFFSET);
  port_apply_window_action(ELEMENTS, WindowDrawAction(CONTEXT));
}

void Ctor8017B60C::V5(BasesListProc *CONTEXT) {
  port_apply_window_action(ELEMENTS, WindowUpdateAction(CONTEXT));
  V3(CONTEXT);
  const s32 TAB = selected_tab();
  const bool EMPTY = LISTS[TAB].COUNT == 0;
  if (EMPTY) SELECTIONS[TAB] = SCROLL_ROWS[TAB] = 0;
  const s16 X = ITEMS_X;
  const s16 Y = (SELECTIONS[TAB] - SCROLL_ROWS[TAB]) * 32 + ITEMS_Y;
  if (CURSOR_X < 0 || CURSOR_Y < 0) {
    CURSOR_X = X;
    CURSOR_Y = Y;
  } else {
    CURSOR_X = (CURSOR_X + X + 1) >> 1;
    CURSOR_Y = (CURSOR_Y + Y + 1) >> 1;
  }
  if (SHOW_CURSOR) {
    // the context is a view of the process and its list contains window links
    const Proc802B0BB8 *PROCESS = reinterpret_cast<const Proc802B0BB8 *>(CONTEXT);
    const bool FOCUS = PROCESS != NULL && !PROCESS->HOLD && !PROCESS->FREEZE &&
      CONTEXT->W.LIST.COUNT != 0 && reinterpret_cast<const LinkPtr *>(CONTEXT->W.LIST.END.PREV)->VAL == this;
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(lbl_80378B04);
    Gfx2DStateEnd();
    DrawMovingHand(CURSOR_X, CURSOR_Y + ((32 - TextLineHeight(-1, lbl_80378AF0)) >> 1), FOCUS);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(lbl_80378AF0);
    Gfx2DStateEnd();
    draw_selected_row(Y, FOCUS);
  }
  if (!EMPTY && SHOW_MARKED) {
    V3(CONTEXT);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(lbl_80378B08);
    Gfx2DStateEnd();
    const s16 MARKER_Y = (MARKED_ROW - SCROLL_ROWS[TAB]) * 32 + ITEMS_Y;
    Gfx2DStateBegin();
    Gfx2DStateBrightness(0x40);
    Gfx2DStateEnd();
    DrawMovingHand(X, MARKER_Y + ((32 - TextLineHeight(-1, lbl_80378AF0)) >> 1), 0);
  }
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#endif
PORT_C_BEGIN

/* tu file ItemListDrawFrame */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
extern "C" {
// the panel behind the item grids with tabs
void ItemListDrawFrame(V8029C298 *GRID, BasesListProc *OWNER) {
  GRID->V2(OWNER);
  ItemGridFrameDraw(0, 0, GRID->RIGHT - GRID->LEFT, GRID->BOTTOM - GRID->TOP, 0xff, 0x10);
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemListDrawRowPanel */
#pragma push
#pragma force_active on
// the light panel behind the selected row of a grid with tabs
void ItemListDrawRowPanel(void *GRID, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s32 FOCUS) {
  DrawMenuGlow(X + (WIDTH >> 1), Y + (HEIGHT >> 1), WIDTH, 0x18, 0x19, 0x4c, FOCUS);
}
#pragma pop

#ifndef __MWERKS__
void Ctor8017B60C::draw_selected_row(s16 Y, u8 FOCUS) {
  ShopGridDrawRowPanel(this, 0, Y, CLIENT_RIGHT - CLIENT_LEFT, 32, FOCUS);
}

void ItemGridTabWindow::draw_selected_row(s16 Y, u8 FOCUS) {
  ItemListDrawRowPanel(this, 0, Y, CLIENT_RIGHT - CLIENT_LEFT, 32, FOCUS);
}
#endif

/* tu file ItemListDrawItem */
#pragma push
#ifdef __MWERKS__
void DrawItem(s32 ITEM, s32 ACTIVE, s16 X, s16 Y);
#endif

#pragma force_active on
// a row of the outfit screen: the item with its uses
void ItemListDrawItem(s32 GRID, s32 X, s32 Y, s32 Z, s32 *ITEM, s32 ACTIVE) {
#ifdef __MWERKS__
  DrawItem(*ITEM, ACTIVE, X, Y);
#else
  DrawItem(*reinterpret_cast<ItemSlot **>(ITEM), ACTIVE, X, Y);
#endif
}
#pragma pop

/* tu file ItemListCanPick */
#pragma push
#pragma force_active on
// whether an item can be picked, grey when not. the screen that made the grid decides
s32 ItemListCanPick(void *GRID, sptr ITEM) {
#ifdef __MWERKS__
    // the word after the base is the callback context in every grid built on it
    ItemGridTabWindowNative *WINDOW = (ItemGridTabWindowNative *)GRID;
    u8 (*ALLOWS)(s32 **, sptr) = WINDOW->BASE.F120;

    if (ALLOWS != NULL) {
        return ALLOWS((s32 **)ITEM, WINDOW->CONTEXT) != 0;
    }
    return 1;
#else
  Ctor8017B60C *WINDOW = static_cast<Ctor8017B60C *>(GRID);
  return WINDOW->ALLOWS == NULL ||
    WINDOW->ALLOWS(reinterpret_cast<const ItemSlot *const *>(ITEM), WINDOW->CALLBACK_CONTEXT) != 0;
#endif
}
#pragma pop

/* tu file ItemListSort */
#pragma push
typedef struct { u8 PAD; } Less_8014304C;
typedef struct { u8 BYTES[0xc]; } TabBytes;
typedef struct { u8 PAD[0x90]; TabBytes TABS[ITEM_TABS]; } GridTabs;
#ifndef __MWERKS__
struct SlotList;
#endif
#pragma opt_strength_reduction off
#pragma force_active on
// sorts the items of every tab
void ItemListSort(GridTabs *GRID) {
#ifdef __MWERKS__
  extern void ItemListSortTab();
  Less_8014304C LESS;
  s32 i;
  for (i = 0; i != ITEM_TABS; i++) {
    (*(void (*)(TabBytes *, Less_8014304C))&ItemListSortTab)(&GRID->TABS[i], LESS);
  }
#else
  reinterpret_cast<Ctor8017B60C *>(GRID)->sort();
#endif
}
#pragma pop

/* tu file ItemListFindRow */
#pragma push
PORT_C_END
#pragma cplusplus on

typedef LinkVal<u32> KeyNode;

struct KeyList : LinkValHead<u32> {
  KeyNode *begin() { return NEXT; }
  KeyNode *end() { return (KeyNode *)&PREV; }
};

inline s32 distance(KeyNode *FIRST, KeyNode *LAST) {
  s32 STEPS = 0;
  while (FIRST != LAST) {
    FIRST = FIRST->NEXT;
    STEPS++;
  }
  return STEPS;
}

struct Equal {};

struct HoldsKey {
  Equal EQUAL;
  u32 KEY;
  HoldsKey(Equal COMPARE, u32 WANTED) : EQUAL(COMPARE), KEY(WANTED) {}
  bool operator()(const KeyNode *NODE) const { return NODE->VAL == KEY; }
};

inline KeyNode *find_if(KeyNode *FIRST, KeyNode *LAST, HoldsKey HOLDS) {
  while (FIRST != LAST && !HOLDS(FIRST)) {
    FIRST = FIRST->NEXT;
  }
  return FIRST;
}

// the grid with its item_tab as a slot without a parameter, the item is still in its register
struct GridOfKeys {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual s32 item_tab();
  u8 PAD4[0x8c];
  KeyList TABS[12];
};

#pragma force_active on
extern "C" {
// the row of an item in its tab, -1 when the grid doesn't have it
s16 ItemListFindRow(GridOfKeys *GRID, uptr ITEM) {
  s32 TAB = GRID->item_tab();
  KeyList *LIST;
  KeyNode *NODE;
  Equal EQUAL;

  if (TAB == ITEM_TAB_NONE) {
    return -1;
  }
  LIST = &GRID->TABS[TAB];
  NODE = find_if(LIST->begin(), LIST->end(), HoldsKey(EQUAL, ITEM));
  {
    s16 ROW = -1;
    if (NODE != LIST->end()) {
      ROW = distance(LIST->begin(), NODE);
    }
    return ROW;
  }
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemListRemove */
#pragma push
// the end pointer comes from an inline, which fixes its register
typedef struct SlotNode {
  struct SlotNode *PREV;
  struct SlotNode *NEXT;
  ItemSlot *ITEM;
} SlotNode;

typedef struct SlotTab {
  u32 COUNT;
  struct { SlotNode *PREV; SlotNode *NEXT; } END;
} SlotTab;

typedef struct GridOfSlots {
  u8 PAD0[0x64];
  s16 SELECTIONS[22];
  SlotTab TABS[ITEM_TABS];
} GridOfSlots;

typedef struct { u8 PAD; } EqualSlot;
typedef struct { EqualSlot EQUAL; ItemSlot *ITEM; } HoldsSlot;
typedef struct { SlotNode *n; } SlotIter;

static inline HoldsSlot holds_slot(EqualSlot EQUAL, ItemSlot *ITEM) {
  HoldsSlot HOLDS;
  HOLDS.EQUAL = EQUAL;
  HOLDS.ITEM = ITEM;
  return HOLDS;
}

static inline SlotNode *find_slot(SlotNode *FIRST, SlotNode *LAST, HoldsSlot HOLDS) {
  while (FIRST != LAST && FIRST->ITEM != HOLDS.ITEM) {
    FIRST = FIRST->NEXT;
  }
  return FIRST;
}

static inline SlotNode *end_of(SlotTab *TAB) { return (SlotNode *) &TAB->END; }
#ifndef __MWERKS__
struct PlainIter;
static void erase_grid_entry(ItemGridEntries &LIST, ItemGridEntry *ENTRY) {
  ENTRY->PREV->NEXT = ENTRY->NEXT;
  ENTRY->NEXT->PREV = ENTRY->PREV;
  ENTRY->~ItemGridEntry();
  __dl__FPv(ENTRY);
  --LIST.COUNT;
}
#endif
#pragma force_active on
// takes an item out of the grid, the selection stays inside its tab
void ItemListRemove(struct Ctor8017B60C *GRID, ItemSlot *ITEM) {
#ifdef __MWERKS__
  extern void ItemListEraseEntry();
  s32 i;
  s16 *SELECTION;
  SlotTab *TAB;
  SlotNode *NODE;
  EqualSlot EQUAL;
  SlotIter NEXT;
  SlotIter POSITION;

  for (i = 0; i < ITEM_TABS; i++) {
    TAB = &((GridOfSlots *)GRID)->TABS[i];
    NODE = find_slot(TAB->END.NEXT, end_of(TAB), holds_slot(EQUAL, ITEM));
    if (NODE != end_of(TAB)) {
      POSITION.n = NODE;
      (*(void (*)(SlotIter *NEXT, SlotTab *TAB, SlotIter *POSITION))&ItemListEraseEntry)(&NEXT, TAB, &POSITION);
      SELECTION = &GRID->SELECTIONS[i];
      if (*SELECTION >= TAB->COUNT) {
        *SELECTION = TAB->COUNT - 1;
      }
      return;
    }
  }
#else
  GRID->remove(ITEM);
#endif
}
#pragma pop

/* tu file ItemListRefreshUnit */
#pragma push
// forget_unit and add_items are always inline so the nested forget_item expands last, and END is an EntryIter changed
// in the loop body. both fix the registers
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma always_inline on

PORT_SECTION(".sdata2") static Val ZERO;

struct ItemWord {
  u32 *P;
  ItemWord(u32 *WORD) : P(WORD) {}
};

struct EntryIter {
  EntryNode *n;
  EntryIter(EntryNode *NODE) : n(NODE) {}
  EntryIter(const EntryIter &OTHER) : n(OTHER.n) {}
};

extern "C" {
#ifdef PORT_GAME_SDK
void *memcpy(void *DEST, const void *SOURCE, u32 SIZE);
#endif
}

struct EqualItem {};
struct HoldsItem {
  EqualItem EQUAL;
  ItemSlot *ITEM;
  HoldsItem(const EqualItem &COMPARE, ItemSlot *WANTED) : EQUAL(COMPARE), ITEM(WANTED) {}
};

struct GridTab {
  u32 COUNT;
  EntryNode *LAST;
  EntryNode *FIRST;
  EntryNode *end() { return (EntryNode *)&LAST; }
  void push_back(const Val &ENTRY) { (*(EntryIter (*)(GridTab *TAB, EntryIter POSITION, const Val &ENTRY))&ItemListInsertEntry)(this, EntryIter(end()), ENTRY); }
};

static inline EntryNode *find(EntryNode *FIRST, EntryNode *LAST, HoldsItem HOLDS) {
  while (FIRST != LAST && FIRST->DATA.ITEM != HOLDS.ITEM) FIRST = FIRST->NEXT;
  return FIRST;
}

// the grid with its tabs as lists, for the functions that change them
struct GridOfEntries {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual s32 item_tab(u32 *ITEM);
  u8 PAD4[0x60];
  s16 SELECTIONS[11];
  u8 PAD7A[0x90 - 0x7A];
  GridTab TABS[12];
};

extern "C" {
static inline void forget_item(GridOfEntries *GRID, ItemSlot *ITEM) {
  extern void ItemListEraseEntry(struct PlainIter *NEXT, s32 *COUNT, struct PlainIter POSITION);
  EqualItem EQUAL;
  s32 j;
  for (j = 0; j < ITEM_TABS; j++) {
    GridTab *TAB = &GRID->TABS[j];
    EntryNode *NODE = find(TAB->FIRST, TAB->end(), HoldsItem(EQUAL, ITEM));
    if (NODE != TAB->end()) {
      (*(EntryIter (*)(GridTab *TAB, EntryIter POSITION))&(*(EntryIter (*)(GridTab *TAB, EntryIter POSITION))&ItemListEraseEntry))(TAB, EntryIter(NODE));
      if ((u32)GRID->SELECTIONS[j] >= TAB->COUNT) GRID->SELECTIONS[j] = TAB->COUNT - 1;
      return;
    }
  }
}
}

static inline void add_item(GridOfEntries *GRID, u32 *ITEM, void *UNIT) {
  s32 TAB = GRID->item_tab(ITEM);
  if (TAB != ITEM_TAB_NONE) {
    GridTab *LIST = &GRID->TABS[TAB];
    Val ENTRY = ZERO;
    ENTRY.ITEM = (ItemSlot *)ITEM;
    ENTRY.UNIT = (Unit802BB9C4 *)UNIT;
    LIST->push_back(ENTRY);
  }
}

static inline void forget_unit(GridOfEntries *GRID, void *UNIT) {
  for (s32 i = 0; i < ITEM_TABS; i++) {
    GridTab *TAB = &GRID->TABS[i];
    EntryIter IT(TAB->FIRST);
    EntryIter END(TAB->end());
    for (; IT.n != END.n; IT.n = IT.n->NEXT) {
      END = EntryIter(END.n);
      if (IT.n->DATA.UNIT == UNIT) {
        forget_item(GRID, IT.n->DATA.ITEM);
      }
    }
  }
}
// the four weapons, then the four other items
static inline void add_items(GridOfEntries *GRID, void *UNIT) {
  for (s32 i = 0; i < 4; i++) {
    u32 *ITEM = (u32 *)UnitGetItem((Unit802BB9C4 *)UNIT, i);
    if (*ITEM == 0) break;
    add_item(GRID, ITEM, UNIT);
  }
  for (s32 j = 0; j < 4; j++) {
    ItemWord ITEM((u32 *)(((Unit802BB9C4 *)UNIT)->ITEMS + 4 + j));
    if (*ITEM.P == 0) break;
    add_item(GRID, ITEM.P, UNIT);
  }
}

#pragma push
#pragma force_active on
// lists the items of a unit again after they changed, the selections stay
extern "C" void ItemListRefreshUnit(Ctor8017B60C *GRID, Unit802BB9C4 *UNIT) {
#ifdef __MWERKS__
  void *HOLDER = UNIT;
  s16 KEPT[11];
  GridOfEntries *ENTRIES = (GridOfEntries *)GRID;

  memcpy(KEPT, ENTRIES->SELECTIONS, sizeof(KEPT));
  forget_unit(ENTRIES, HOLDER);
  add_items(ENTRIES, HOLDER);
  memcpy(ENTRIES->SELECTIONS, KEPT, sizeof(KEPT));
  for (s32 i = 0; i < ITEM_TABS; i++) {
    if ((u32)ENTRIES->SELECTIONS[i] >= ENTRIES->TABS[i].COUNT) ENTRIES->SELECTIONS[i] = ENTRIES->TABS[i].COUNT - 1;
  }
#else
  for (s32 i = 0; i < ITEM_TABS; ++i) {
    ItemGridEntries &LIST = GRID->LISTS[i];
    Link *NODE = LIST.END.NEXT;
    while (NODE != &LIST.END) {
      ItemGridEntry *ENTRY = static_cast<ItemGridEntry *>(NODE);
      NODE = NODE->NEXT;
      if (ENTRY->UNIT == UNIT) erase_grid_entry(LIST, ENTRY);
    }
  }
  GRID->append_unit(UNIT);
  for (s32 i = 0; i < ITEM_TABS; ++i) {
    if ((u32)GRID->SELECTIONS[i] >= GRID->LISTS[i].COUNT) GRID->SELECTIONS[i] = GRID->LISTS[i].COUNT - 1;
  }
#endif
}
#pragma pop
#pragma always_inline reset
#pragma pop
PORT_C_BEGIN

/* tu file ItemListAdd */
#pragma push
PORT_C_END
#pragma cplusplus on

struct LinkIter {
  Link *n;
  LinkIter(Link *NODE) : n(NODE) {}
  LinkIter(const LinkIter &OTHER) : n(OTHER.n) {}
};

struct AppendList {
  u32 COUNT;
  Link END;
  LinkIter end() { return LinkIter(&END); }
  void push_back(const Val &ENTRY) { (*(LinkIter (*)(AppendList *TAB, LinkIter POSITION, const Val &ENTRY))&(*(LinkIter (*)(AppendList *TAB, LinkIter POSITION, const Val &ENTRY))&ItemListInsertEntry))(this, end(), ENTRY); }
};

// the grid with its item_tab as a slot without a parameter, the item is still in its register
struct GridToFill {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual s32 item_tab();
  u8 PAD4[0x8c];
  AppendList TABS[12];
};

#pragma force_active on
// puts an item into its tab. UNIT has it, or nobody when it is in the convoy
extern "C" void ItemListAdd(GridToFill *GRID, void *ITEM, sptr UNIT) {
#ifdef __MWERKS__
  s32 TAB = GRID->item_tab();
  if (TAB != ITEM_TAB_NONE) {
    AppendList *LIST = &GRID->TABS[TAB];
    Val ENTRY = ZERO;
    ENTRY.ITEM = (ItemSlot *)ITEM;
    ENTRY.UNIT = (Unit802BB9C4 *)UNIT;
    LIST->push_back(ENTRY);
  }
#else
  reinterpret_cast<Ctor8017B60C *>(GRID)->append(static_cast<ItemSlot *>(ITEM), reinterpret_cast<Unit802BB9C4 *>(UNIT));
#endif
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemListSelected */
#pragma push
PORT_C_END
#pragma cplusplus on

struct SelectionNode {
  SelectionNode *PREV;
  SelectionNode *NEXT;
  ItemGridSelection DATA;
};

struct SelectionList {
  u32 COUNT;
  SelectionNode *LAST;
  SelectionNode *FIRST;
};

inline SelectionNode *selection_at(s32 ROW, SelectionNode *NODE) {
  s16 STEPS = ROW;
  if (STEPS >= 0) {
    while (STEPS > 0) {
      NODE = NODE->NEXT;
      STEPS--;
    }
  } else {
    while (STEPS < 0) {
      NODE = NODE->PREV;
      STEPS++;
    }
  }
  return NODE;
}

#pragma force_active on
extern "C" {
// the selected item and who has it, NULL on an empty tab
ItemGridSelection *ItemListSelected(Ctor8017B60C *GRID) {
#ifdef __MWERKS__
  s32 TAB = GRID->selected_tab();
  s16 *ROW = &GRID->SELECTIONS[TAB];
  SelectionList *LIST = (SelectionList *)&GRID->LISTS[TAB];
  if (LIST->COUNT == 0) {
    return 0;
  }
  return &selection_at(*ROW, LIST->FIRST)->DATA;
#else
  return GRID->selection();
#endif
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemListClear */
#pragma push
PORT_C_END
#pragma cplusplus on
struct ClearedTab {
  u8 PAD0[0xC];
  void run();
};
typedef void (ClearedTab::*TabMethod)();
struct CallMethod {
  TabMethod METHOD;
  CallMethod(TabMethod CALLED) : METHOD(CALLED) {}
  void operator()(ClearedTab &TAB) { (TAB.*METHOD)(); }
};
struct GridToClear {
  u8 PAD0[0x4E];
  u8 SCROLL_ROWS[0x16];
  u8 SELECTIONS[0x16];
  u8 PAD7A[0x16];
  ClearedTab TABS[ITEM_TABS];
};
extern "C" {
#ifdef PORT_GAME_SDK
void *memset(void *DEST, s32 VALUE, u32 SIZE);
#endif
// ListClear
extern void * lbl_8029C358[];

static inline void for_each_tab(ClearedTab *FIRST, ClearedTab *LAST, CallMethod CLEAR) {
  for (; FIRST != LAST; FIRST++) {
    CLEAR(*FIRST);
  }
}
}

#pragma force_active on
extern "C" {
// empties the grid
void ItemListClear(GridToClear *GRID) {
  memset(GRID->SCROLL_ROWS, 0, 0x16);
  memset(GRID->SELECTIONS, 0, 0x16);
  CallMethod CLEAR((*(TabMethod (*))&(*(TabMethod (*))&lbl_8029C358)));
  for_each_tab(GRID->TABS, GRID->TABS + ITEM_TABS, CLEAR);
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemListCursorPosition */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
#ifdef __MWERKS__
extern "C" {
// where the selected row is on the screen, for the help window
void ItemListCursorPosition(Pt8014071C *OUT, const Ctor8017B60C *GRID) {
  Pt8014071C ON_SCREEN;
  Pt8014071C POSITION;
  s32 TAB = GRID->selected_tab();
  s16 X = GRID->ITEMS_X;
  s16 ROW = GRID->SELECTIONS[TAB] - GRID->SCROLL_ROWS[TAB];
  s16 Y = GRID->ITEMS_Y;

  POSITION.X = X;
  POSITION.Y = (ROW << 5) + Y;
  *OUT = *WindowToScreen(window_record(GRID), &ON_SCREEN, &POSITION);
}
#pragma force_active off
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file ItemListSelectedRow */
#pragma push
PORT_C_END
#pragma cplusplus on
// a record of its own, on the host the class has the selections in another place
struct GridSelections {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual s32 selected_tab();
  u8 PAD4[0x60];
  s16 SELECTIONS[1];
};
// the s16 local moves the lwz r0 epilogue load above the final lha
#pragma force_active on
// the selected row of the tab that shows
extern "C" s16 ItemListSelectedRow(GridSelections *GRID) {
  s16 ROW = GRID->SELECTIONS[GRID->selected_tab()];
  return ROW;
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemListClampSelection */
#pragma push
PORT_C_END
#pragma cplusplus on

#ifdef __MWERKS__
static inline TabRows *shown_rows(Ctor8017B60C *GRID) { return (TabRows *)((s16 *)GRID + GRID->selected_tab()); }
static inline u32 shown_count(Ctor8017B60C *GRID) { u32 *COUNT = &GRID->LISTS[GRID->selected_tab()].COUNT; return *COUNT; }

// as ItemListSelect
static inline void select_row(Ctor8017B60C *GRID, s16 ROW) {
  TabRows *ROWS;
  u32 COUNT;
  s32 VISIBLE;

  if (ROW > shown_count(GRID) - 1) {
    ROW = shown_count(GRID) - 1;
  }
  if (ROW < 0) {
    ROW = 0;
  }
  ROWS = shown_rows(GRID);
  COUNT = shown_count(GRID);
  VISIBLE = GRID->VISIBLE_ROWS;
  if (COUNT <= VISIBLE) {
    ROWS->SELECTION = ROW;
    ROWS->FIRST = 0;
  } else if (COUNT - ROW < VISIBLE) {
    ROWS->SELECTION = ROW;
    ROWS->FIRST = COUNT - VISIBLE;
  } else if (ROWS->FIRST < ROW && ROW - ROWS->FIRST < VISIBLE - 1) {
    ROWS->SELECTION = ROW;
  } else if (ROW == 0) {
    ROWS->FIRST = ROW;
    ROWS->SELECTION = ROW;
  } else {
    ROWS->SELECTION = ROW;
    ROWS->FIRST = ROW - 1;
  }
}
#endif

#pragma force_active on
// brings the selection back into the tab and onto the visible rows, after items came or went
extern "C" void ItemListClampSelection(Ctor8017B60C *GRID) {
#ifdef __MWERKS__
  select_row(GRID, shown_rows(GRID)->SELECTION);
#else
  GRID->select_index(GRID->SELECTIONS[GRID->selected_tab()]);
#endif
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemListSelect */
#pragma push
PORT_C_END
#pragma cplusplus on

#ifdef __MWERKS__
#pragma push
#pragma force_active on
extern "C" {
// selects a row. the list only scrolls when the row doesn't show, then it is the second visible one if it can be
void ItemListSelect(Ctor8017B60C *GRID, s16 ROW) {
  TabRows *ROWS;
  u32 COUNT;
  s16 VISIBLE;
  u32 *SIZE;

  if (ROW > shown_count(GRID) - 1) {
    ROW = shown_count(GRID) - 1;
  }
  if (ROW < 0) {
    ROW = 0;
  }
  ROWS = (TabRows *)((s16 *)GRID + GRID->selected_tab());
  SIZE = &GRID->LISTS[GRID->selected_tab()].COUNT;
  COUNT = *SIZE;
  VISIBLE = GRID->VISIBLE_ROWS;
  if (COUNT <= GRID->VISIBLE_ROWS) {
    ROWS->SELECTION = ROW;
    ROWS->FIRST = 0;
  } else if (COUNT - ROW < VISIBLE) {
    ROWS->SELECTION = ROW;
    ROWS->FIRST = COUNT - VISIBLE;
  } else if (ROWS->FIRST < ROW && ROW - ROWS->FIRST < VISIBLE - 1) {
    ROWS->SELECTION = ROW;
  } else if (ROW == 0) {
    ROWS->FIRST = ROW;
    ROWS->SELECTION = ROW;
  } else {
    ROWS->SELECTION = ROW;
    ROWS->FIRST = ROW - 1;
  }
}
#pragma force_active off
}
#endif
#pragma pop
#pragma pop
PORT_C_BEGIN

/* tu file ItemListPageFlip */
#pragma push
PORT_C_END
#pragma cplusplus on
extern "C" {
extern ProcWord lbl_8029C388[];
BasesListProc *WindowListInit(BasesListProc *PROCESS);
}

#pragma force_active on
extern "C" {
// turns the page of a grid to another tab, DIRECTION is a PageFlip. OWNER waits until it is done
void ItemListPageFlip(Ctor8017B60C *GRID, Proc802B0BB8 *OWNER, s32 PAGE, s32 DIRECTION) {
  ItemListPageFlipProc *PROC;

  if (PAGE != GRID->selected_tab()) {
    GRID->MOVE_TICKS = 6;
    // the creator returns the generic process record, this script starts the page flip process
    PROC = PROC_VIEW_OF(ItemListPageFlipProc, ProcStartBlocking(lbl_8029C388, OWNER));
#ifndef __MWERKS__
    if (PROC == NULL) return;
#endif
    if (PROC != NULL) {
      WindowListInit(BASES_LIST_OF(PROC));
    }
    WindowAdd(BASES_LIST_OF(PROC), GRID);
    PROC->W.PAGE = PAGE;
    PROC->W.DIRECTION = DIRECTION;
  }
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemTabsInput */
#pragma push
PORT_C_END
#pragma cplusplus on

#include "game/menu/vslots7.h"

#pragma force_active on
extern "C" {
// slot 7 of a window that takes its input in slot 6
void ItemTabsInput(VSlots7 *WINDOW) {
  WINDOW->v6();
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemTabsMoveCursor */
#pragma push
PORT_C_END
#pragma cplusplus on
#ifndef __MWERKS__
void Ctor8017B60C::flip_page(Proc802B0BB8 *OWNER, s32 PAGE, s32 DIRECTION) {
  ItemListPageFlip(this, OWNER, PAGE, DIRECTION);
}
#endif

#pragma force_active on
extern "C" {
// left and right go to the next tab and around at the ends, the arrow on that side lights up
void ItemTabsMoveCursor(Ctor8017B370 *TABS, Proc802B0BB8 *OWNER) {
    s32 TAB;
    s32 NEXT;
    u32 REPEATED;

    if (event_has_input()) return;
#ifndef __MWERKS__
    // a button of the same frame acts on the item picked here, but the script behind it asks for the picked item again
    // after the flip. the original then gets another item, or none on an empty tab, and reads past a table or through
    // null
    if (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held) & (PAD_KEY_A | PAD_KEY_B | PAD_KEY_X | PAD_KEY_Y)) return;
#endif
    REPEATED = PLAYER_PAD->trig;
    TAB = TABS->TAB;
    if (REPEATED & PAD_ANY_LEFT) {
        NEXT = TAB - 1;
        if (TAB == 0) NEXT = ITEM_TABS - 1;
        if (TAB != NEXT) {
            TABS->FIRST.JUMP_TICK = 1;
            TABS->FIRST.JUMPS = 1;
            Ctor8017B60C *GRID = static_cast<Ctor8017B60C *>(TABS->PARENT);
            GRID->flip_page(OWNER, NEXT, FLIP_FROM_LEFT);
            SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE2", 100);
        }
    } else if (REPEATED & PAD_ANY_RIGHT) {
        NEXT = TAB + 1;
        if (TAB == ITEM_TABS - 1) NEXT = 0;
        if (TAB != NEXT) {
            TABS->LAST.JUMP_TICK = 1;
            TABS->LAST.JUMPS = 1;
            Ctor8017B60C *GRID = static_cast<Ctor8017B60C *>(TABS->PARENT);
            GRID->flip_page(OWNER, NEXT, FLIP_FROM_RIGHT);
            SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE2", 100);
        }
    }
}
#pragma force_active off
}
#ifndef __MWERKS__
void Ctor8017B370::input_with_context(BasesListProc *CONTEXT) {
  ItemTabsMoveCursor(this, process_of(CONTEXT));
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file ItemTabsDrawArrows */
#pragma push
PORT_C_END
#pragma cplusplus on

struct TabArrow {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void draw(void *DRAW_FLAGS);
  u8 PAD4[0x24];
};

struct TabsWithArrows {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void V3(BasesListProc *OWNER);
  u8 PAD4[0x30];
  void *DRAW_FLAGS;
  u8 PAD38[0x50];
  TabArrow FIRST;
  TabArrow LAST;
};

#pragma force_active on
extern "C" {
// draws the arrows at both ends of the tabs
#ifdef __MWERKS__
void ItemTabsDrawArrows(TabsWithArrows *TABS, BasesListProc *OWNER) {
  TABS->V3(OWNER);
  TABS->FIRST.draw(TABS->DRAW_FLAGS);
  TABS->LAST.draw(TABS->DRAW_FLAGS);
#else
void ItemTabsDrawArrows(Ctor8017B370 *TABS, BasesListProc *OWNER) {
  TABS->V5(OWNER);
#endif
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemTabsDraw */
#pragma push
PORT_C_END
#pragma cplusplus on

#include "game/gxcolor.h"

struct TabIcons {
  u8 PAD0[0x44];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void draw_tab(s32 X, s32 Y, s32 DEPTH, GXColor *COLOR, void *DRAW_FLAGS, s32 TAB);
};

struct TabsWithIcons {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void V3(BasesListProc *OWNER);
  u8 PAD4[6];
  s16 LEFT;
  u8 PADC[2];
  s16 RIGHT;
  u8 PAD10[0x24];
  void *DRAW_FLAGS;
  u8 PAD38[4];
  s32 TAB;
  TabIcons ICONS;
};

#pragma force_active on
// draws the eleven tabs, the one that shows is in front and the others are dark
#ifdef __MWERKS__
extern "C" void ItemTabsDraw(TabsWithIcons *TABS, BasesListProc *OWNER) {
  s32 i;
  f32 X;
  f32 DEPTH;
  f32 STEP;
  GXColor ACTIVE;
  GXColor INACTIVE;

  TABS->V3(OWNER);
  DEPTH = lbl_80378AF0;
  STEP = (s16)(TABS->RIGHT - TABS->LEFT) / lbl_80378B0C;
  X = lbl_80378AF4;
  ACTIVE.r = 0xFF;
  ACTIVE.g = 0xFF;
  ACTIVE.b = 0xFF;
  ACTIVE.a = 0xFF;
  INACTIVE.r = 0x30;
  INACTIVE.g = 0x30;
  INACTIVE.b = 0x30;
  INACTIVE.a = 0xFF;
  for (i = 0; i < ITEM_TABS; i++) {
    if (i == TABS->TAB) {
      TABS->ICONS.draw_tab(X, lbl_80378AF4, 0, &ACTIVE, TABS->DRAW_FLAGS, i);
    } else {
      TABS->ICONS.draw_tab(X, lbl_80378AF4, DEPTH, &INACTIVE, TABS->DRAW_FLAGS, i);
    }
    X += STEP;
    DEPTH += lbl_80378AF0;
  }
#else
extern "C" void ItemTabsDraw(Ctor8017B370 *TABS, BasesListProc *OWNER) {
  TABS->V4(OWNER);
#endif
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemTabIconDraw */
#pragma push
PORT_C_END
#pragma cplusplus on

// a sheet of icons, with either one texture or one that has its colours apart
struct TabIconSheet {
  u8 PAD0[4];
  u8 TEXTURE[0x20];
  u8 PALETTE[0x1C];
  u8 HAS_PALETTE;
  u8 PAD41[3];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual s32 columns();
  virtual void v13();
  virtual s32 icon_width();
  virtual s32 icon_height();
  virtual void v16();
  virtual void draw_tab(s16 X, s16 Y, s16 DEPTH, GXColor *COLOR, u16 FLAGS, s32 TAB);
};

#ifdef __MWERKS__
// the native view of the item grid icon sheet
typedef TabIconSheet ItemGridIcons;
#endif

extern "C" {
void Gfx2DSetPiece(f32 X, f32 Y, f32 U, f32 V, f32 WIDTH, f32 HEIGHT);
void Gfx2DSetDrawDepth(f32 DEPTH);
void Gfx2DEndDraw(void);
void Gfx2DBeginDraw(u8 KIND);
void Gfx2DSetGXColor(GXColor COLOR);
void Gfx2DStatePaletteTexture(void *TEXTURE, void *PALETTE, s32 UNUSED, u16 FLAGS);
}

#pragma use_lmw_stmw on
#pragma force_active on
// draws the icon of a tab, lbl_80280210 has their numbers in the sheet
extern "C" void ItemTabIconDraw(ItemGridIcons *ICONS, s16 X, s16 Y, s16 DEPTH, GXColor *COLOR, u16 FLAGS, s32 TAB) {
#ifdef __MWERKS__
  s32 ICON;
  f32 U;
  f32 V;

  ICON = (*(s32 (*)[])&lbl_80280210)[TAB] - 1;
  Gfx2DStateBegin();
  if (ICONS->HAS_PALETTE) {
    Gfx2DStatePaletteTexture(ICONS->TEXTURE, ICONS->PALETTE, 0, FLAGS | 1);
  } else {
    Gfx2DStateTexture((Gfx2DWords8 *)ICONS->TEXTURE, FLAGS | 1);
  }
  Gfx2DStateEnd();
  U = (ICON % ICONS->columns()) * ICONS->icon_width();
  V = (ICON / ICONS->columns()) * ICONS->icon_height();
  Gfx2DBeginDraw(1);
  Gfx2DSetPiece(X, Y, U, V, ICONS->icon_width(), ICONS->icon_height());
  Gfx2DSetDrawDepth(DEPTH);
  Gfx2DSetGXColor(*COLOR);
  Gfx2DEndDraw();
#else
  ICONS->draw_tab(X, Y, DEPTH, *COLOR, FLAGS, TAB);
#endif
}
#pragma pop
#ifndef __MWERKS__
ItemGridIcons::ItemGridIcons() {
  load();
}

const char *ItemGridIcons::path() const {
  return "window/icon.tpl";
}

void ItemGridIcons::draw_tab(s16 X, s16 Y, s16 Z, GXColor COLOR, u16 FLAGS, s32 INDEX) {
  const s32 TILE = lbl_80280210[INDEX];
  Gfx2DStateBegin();
  select_texture(FLAGS | 1);
  Gfx2DStateEnd();
  quad(X, Y, TILE);
  Gfx2DSetDrawDepth(Z);
  Gfx2DSetGXColor(COLOR);
  Gfx2DEndDraw();
}

void Ctor8017B370::V4(BasesListProc *OWNER) {
  V3(OWNER);
  const f32 STEP = (s16)(RIGHT - LEFT) / lbl_80378B0C;
  f32 X = 0;
  GXColor ACTIVE = {0xFF, 0xFF, 0xFF, 0xFF};
  GXColor INACTIVE = {0x30, 0x30, 0x30, 0xFF};
  for (s32 i = 0; i < ITEM_TABS; i++) {
    ICONS.draw_tab((s16)X, 0, i == TAB ? 0 : i + 1, i == TAB ? ACTIVE : INACTIVE, DRAW_FLAGS, i);
    X += STEP;
  }
}

void Ctor8017B370::V5(BasesListProc *OWNER) {
  V3(OWNER);
  FIRST.draw_arrow(DRAW_FLAGS, false);
  LAST.draw_arrow(DRAW_FLAGS, false);
}
#endif
PORT_C_BEGIN

PORT_SECTION(".sdata2") const f32 lbl_80378AF0 = 1.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378AF4 = 0.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378AF8 = 8.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378AFC = -32.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378B00 = 32.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378B04 = -2.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378B08 = -1.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378B0C = 11.0f;
#pragma pop

/* tu file ShopGridDestroy */
#ifndef __MWERKS__
struct Rec801455E4;
#endif
#pragma push
#ifdef __MWERKS__
extern u8 __vt__12Ctor8017B60C[];
#endif
void __destroy_arr(void *ARRAY, void *DESTRUCTOR, u32 SIZE, u32 COUNT);
Win8029C270 *ListWindowDestroy(Win8029C270 *WINDOW, s16 FLAGS);
void __dl__FPv(void *OBJECT);

#pragma force_active on
// the destructor of the shop grid
GridObject *ShopGridDestroy(GridObject *GRID, s16 FLAGS) {
#ifdef __MWERKS__
  extern void *ItemListTabDestroy(void *TAB, s32 FLAGS);
  if (GRID) {
    GRID->VT = lbl_8029C3C0;
    if (GRID) {
      GRID->VT = VTABLE_ADDRESS8028EBB8(__vt__12Ctor8017B60C);
      __destroy_arr(GRID->TABS, ItemListTabDestroy, 0xc, ITEM_TABS);
      ListWindowDestroy((Win8029C270 *)GRID, 0);
    }
    if (FLAGS > 0) __dl__FPv(GRID);
  }
  return GRID;
#else
  if (GRID != NULL) {
    ShopItemGridWindow *WINDOW = reinterpret_cast<ShopItemGridWindow *>(GRID);
    if (FLAGS > 0) delete WINDOW;
    else WINDOW->~ShopItemGridWindow();
  }
  return GRID;
#endif
}
#pragma pop

/* tu file ItemListTabDestroy */
#pragma push
#include "game/bases/item_group_list.h"
typedef struct PlainIter { Rec801455E4D1 *n; } PlainIter;
#ifndef __MWERKS__
struct TabToClear;
#endif
#pragma force_active on
// the destructor of one tab
Rec801455E4 *ItemListTabDestroy(Rec801455E4 *TAB, s32 FLAGS) {
#ifdef __MWERKS__
  extern void ItemListEraseEntries();
#else
  extern LinkIter ItemListEraseEntries(struct TabToClear *TAB, LinkIter FIRST, LinkIter LAST);
#endif
  if (TAB) {
    if (TAB) {
      if (TAB) {
        PlainIter LAST, FIRST, NEXT;
        LAST.n = &TAB->head;
        FIRST.n = TAB->head.next;
        (*(void (*)(PlainIter *NEXT, Rec801455E4 *TAB, PlainIter *FIRST, PlainIter *LAST))&ItemListEraseEntries)(&NEXT, TAB, &FIRST, &LAST);
      }
    }
    if ((s16)FLAGS > 0) __dl__FPv(TAB);
  }
  return TAB;
}
#pragma pop

/* tu file ShopGridSelectTabNop */
#pragma push
#pragma force_active on
// the shop grid has one tab: nothing to select, it is always the first
void ShopGridSelectTabNop(void) {

}
#pragma pop

/* tu file ShopGridSelectedTab */
#pragma push
#pragma force_active on
// a shop has one tab, the first
s32 ShopGridSelectedTab(void) {
    return 0;
}
#pragma pop

/* tu file ShopGridRestoreTabNop */
#pragma push
#pragma force_active on
// a shop has no tab to remember
void ShopGridRestoreTabNop(void) {

}
#pragma pop

/* tu file ShopGridTabOf */
#pragma push
PORT_C_END
#pragma cplusplus on

struct GridWithTabs {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void selected_tab();
};

extern "C" {
#pragma push
#pragma force_active on
// every item of a shop goes into the tab that shows
void ShopGridTabOf(GridWithTabs *GRID) {
  GRID->selected_tab();
}
#pragma pop
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemListLayOut */
#pragma push
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
#endif
void *ListScrollBarConstruct(void *BAR, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
void WindowRemoveChild(GridFrame *OWNER, GridFrame *WINDOW);
void WindowAddChild(GridFrame *OWNER, GridFrame *WINDOW);

static inline void set_client_edges(GridFrame *GRID, s16 LEFT, s16 TOP, s16 RIGHT, s16 BOTTOM) {
  GRID->CLIENT_LEFT = LEFT;
  GRID->CLIENT_TOP = TOP;
  GRID->CLIENT_RIGHT = RIGHT;
  GRID->CLIENT_BOTTOM = BOTTOM;
}

#pragma force_active on
// slot 8 of an item grid: sets its client area and puts a new scroll bar at the right of it
void ItemListLayOut(GridFrame *GRID) {
#ifdef __MWERKS__
  void *BAR;
  set_client_edges(GRID, 3, 6, (s16)(GRID->RIGHT - GRID->LEFT) - 3, (s16)(GRID->BOTTOM - GRID->TOP) - 6);
  if (GRID->SCROLLBAR != NULL) {
    WindowRemoveChild(GRID, GRID->SCROLLBAR);
  }
  BAR = __nw__FUl(0x9C);
  if (BAR != NULL) {
    BAR = ListScrollBarConstruct(BAR, (s16)(GRID->CLIENT_RIGHT - GRID->CLIENT_LEFT) - 0xC, 0, 9, (s16)(GRID->CLIENT_BOTTOM - GRID->CLIENT_TOP), GRID->LAYER - 5);
  }
  GRID->SCROLLBAR = (GridFrame *)BAR;
  ((Win8029B91C *)GRID->SCROLLBAR)->STYLE = 1;
  WindowAddChild(GRID, GRID->SCROLLBAR);
#else
  reinterpret_cast<Ctor8017B60C *>(GRID)->Ctor8017B60C::V8();
#endif
}
#pragma pop

/* tu file ItemListSelectTab */
#pragma push
#pragma force_active on
// shows another tab, and remembers it for the next grid
void ItemListSelectTab(void *GRID, s32 TAB) {
#ifdef __MWERKS__
    ((ItemGridTabWindowNative *)GRID)->TABS->TAB = TAB;
    lbl_80375D90 = TAB;
#else
  static_cast<ItemGridTabWindow *>(GRID)->select_tab(TAB);
  lbl_80375D90 = TAB;
#endif
}
#pragma pop

/* tu file SecondhandGridDestroy */
#pragma push
#pragma force_active on
// the destructor of the secondhand grid
void *SecondhandGridDestroy(void *GRID, s16 FLAGS) {
#ifdef __MWERKS__
  extern void *ItemListTabDestroy(void *TAB, s32 FLAGS);
  if (GRID != NULL) {
    ((Win8029C298 *)GRID)->VT = lbl_8029C448;
    if (GRID != NULL) {
      ((Win8029C298 *)GRID)->VT = lbl_8029C49C;
      if (GRID != NULL) {
        ((Win8029C298 *)GRID)->VT = VTABLE_ADDRESS8028EBB8(__vt__12Ctor8017B60C);
        (*(void (*)(void *, void *(*)(void *TAB, s16 FLAGS), u32, u32))&__destroy_arr)(((Win8017B60C *) GRID)->F90, (void *(*)(void *TAB, s16 FLAGS))ItemListTabDestroy, 0xC, ITEM_TABS);
        ListWindowDestroy((Win8029C270 *)GRID, 0);
      }
    }
    if (FLAGS > 0) {
      __dl__FPv(GRID);
    }
  }
  return GRID;
#else
  if (GRID != NULL) {
    SecondhandItemGridWindow *WINDOW = static_cast<SecondhandItemGridWindow *>(GRID);
    if (FLAGS > 0) delete WINDOW;
    else WINDOW->~SecondhandItemGridWindow();
  }
  return GRID;
#endif
}
#pragma pop

/* tu file ItemListSelectedTab */
#pragma push
#pragma force_active on
// the tab that shows
s32 ItemListSelectedTab(void *GRID) {
#ifdef __MWERKS__
    return ((ItemGridTabWindowNative *)GRID)->TABS->TAB;
#else
  return static_cast<ItemGridTabWindow *>(GRID)->selected_tab();
#endif
}
#pragma pop

/* tu file ItemListRestoreTab */
#pragma push
PORT_C_END
#pragma cplusplus on

struct GridToRestore {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void select_tab(void *TAB);
};

extern "C" {
#pragma push
#pragma force_active on
// a new grid opens on the tab the last one was on
void ItemListRestoreTab(GridToRestore *GRID) {
#ifdef __MWERKS__
  GRID->select_tab((*(void *(*))&lbl_80375D90));
#else
  reinterpret_cast<ItemGridTabWindow *>(GRID)->select_tab(lbl_80375D90);
#endif
}
#pragma pop
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemListDestroy */
#pragma push
#pragma force_active on
// the destructor of the grids with tabs
GridObject *ItemListDestroy(GridObject *GRID, s16 FLAGS) {
#ifdef __MWERKS__
  extern void *ItemListTabDestroy(void *TAB, s32 FLAGS);
  if (GRID) {
    GRID->VT = lbl_8029C49C;
    if (GRID) {
      GRID->VT = VTABLE_ADDRESS8028EBB8(__vt__12Ctor8017B60C);
      __destroy_arr(GRID->TABS, ItemListTabDestroy, 0xc, ITEM_TABS);
      ListWindowDestroy((Win8029C270 *)GRID, 0);
    }
    if (FLAGS > 0) __dl__FPv(GRID);
  }
  return GRID;
#else
  if (GRID != NULL) {
    ItemGridTabWindow *WINDOW = reinterpret_cast<ItemGridTabWindow *>(GRID);
    if (FLAGS > 0) delete WINDOW;
    else WINDOW->~ItemGridTabWindow();
  }
  return GRID;
#endif
}
#pragma pop

/* tu file ItemTabsDestroy */
#pragma push
PORT_C_END
#pragma cplusplus on

#include "game/menu/vobj28.h"

struct IconSheetSlots {
  u8 PAD0[0x44];
  virtual void v0();
  virtual void v1();
  virtual void v2();
};

struct TabsObject {
  void *VT;
  u8 PAD4[0x3c];
  IconSheetSlots ICONS;
  VObj28 FIRST;
  VObj28 LAST;
};

extern "C" {
#ifdef __MWERKS__
extern u8 __vt__12Ctor8017B370[];
#endif
}
#include "game/bases/item_list_vtbl.h"

extern "C" {
#pragma push
#pragma force_active on
// the destructor of the tabs: the two arrows and the icons give up their textures
TabsObject *ItemTabsDestroy(TabsObject *TABS, s16 FLAGS) {
#ifdef __MWERKS__
  if (TABS != NULL) {
    TABS->VT = VTABLE_ADDRESS8028EBB8(__vt__12Ctor8017B370);
    if (&TABS->LAST != NULL) {
      *(void **)&TABS->LAST = VTABLE_ADDRESS_8028E1BC(__vt__9V8029F5E0);
      TABS->LAST.v2();
    }
    if (&TABS->FIRST != NULL) {
      *(void **)&TABS->FIRST = VTABLE_ADDRESS_8028E1BC(__vt__9V8029F5E0);
      TABS->FIRST.v2();
    }
    if (&TABS->ICONS != NULL) {
      ((IconSheet8005A498Native *)&TABS->ICONS)->DISPATCH = lbl_8029C56C;
      TABS->ICONS.v2();
    }
    if (TABS != NULL) {
      TABS->VT = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
      if (TABS != NULL) {
        TABS->VT = __vt__9V80299D84;
      }
    }
    if (FLAGS > 0) __dl__FPv(TABS);
  }
  return TABS;
#else
  if (TABS != NULL) {
    Ctor8017B370 *WINDOW = reinterpret_cast<Ctor8017B370 *>(TABS);
    if (FLAGS > 0) delete WINDOW;
    else WINDOW->~Ctor8017B370();
  }
  return TABS;
#endif
}
#pragma pop
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemTabIconsDestroy */
#pragma push
PORT_C_END
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// the destructor of the icons of the tabs
ItemGridIcons *ItemTabIconsDestroy(ItemGridIcons *ICONS, s16 FLAGS) {
#ifdef __MWERKS__
  if (ICONS) {
    ((IconSheet8005A498Native *)ICONS)->DISPATCH = lbl_8029C56C;
    ICONS->v2();
    if (FLAGS > 0) {
      __dl__FPv(ICONS);
    }
  }
  return ICONS;
#else
  if (ICONS != NULL) {
    ICONS->~ItemGridIcons();
    if (FLAGS > 0) __dl__FPv(ICONS);
  }
  return ICONS;
#endif
}
#pragma pop
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ListClear */
#pragma push
#pragma force_active on
// empties a list. the small functions below are the parts of it that the original did not inline
void ListClear(LinkList *LIST) {
  extern u32 *ListGetCountRef(u32 *COUNT);
  extern void ListFreeNode(Link *END, Link *NODE, s32 COUNT);
  extern Link *ListGetEnd(LinkList *LIST);
  extern void ListDestroyValueNop(LinkList *LIST, u8 *DATA);
  LinkList *ListGetAllocator(LinkList *LIST);
  extern void ListUnlinkRange(Link *FIRST, Link *LAST);
  Link *DEAD;
  Link *END;
  Link *NODE;

  END = &LIST->END;
  NODE = END->NEXT;
  if (NODE != END) {
    ListUnlinkRange(NODE, END->PREV);
    while (NODE != END) {
      ListDestroyValueNop(ListGetAllocator(LIST), ((LinkData *)NODE)->DATA);
      DEAD = NODE;
      NODE = NODE->NEXT;
      ListFreeNode(ListGetEnd(LIST), DEAD, 1);
      (*ListGetCountRef(&LIST->COUNT))--;
    }
  }
}
#pragma pop

/* tu file ListUnlinkRange */
#pragma push
#pragma force_active on
// takes the nodes from FIRST to LAST out of their list
void ListUnlinkRange(Link *FIRST, Link *LAST) {
    FIRST->PREV->NEXT = LAST->NEXT;
    LAST->NEXT->PREV = FIRST->PREV;
}
#pragma pop

/* tu file ListFreeNode */
#pragma push
#pragma force_active on
void ListFreeNode(Link *END, Link *NODE, s32 COUNT) {
  __dl__FPv(NODE);
}
#pragma pop

/* tu file ListDestroyValueNop */
#pragma push
#pragma force_active on
// the values have nothing to give up
void ListDestroyValueNop(LinkList *LIST, u8 *DATA) {
}
#pragma pop

/* tu file ItemListSortTab */
#pragma push
#pragma use_lmw_stmw on
#include "game/bases/sorted_slot.h"
typedef struct SortNode { struct SortNode *PREV; struct SortNode *NEXT; SortedSlot *SLOT; } SortNode;
typedef struct SlotList { u32 COUNT; SortNode END; } SlotList;

void ListInit(void *LIST);
void ItemListMerge(SlotList *LIST, SlotList *OTHER, Less_8014304C LESS);

static inline SortNode *next_of(const SortNode *NODE) { return NODE->NEXT; }

static inline void turn_around(SortNode *NODE) {
  SortNode *HELD = NODE->PREV;
  NODE->PREV = next_of(NODE);
  NODE->NEXT = HELD;
}

static inline void swap(SortNode **LEFT, SortNode **RIGHT) {
  SortNode *HELD = *LEFT;
  *LEFT = *RIGHT;
  *RIGHT = HELD;
}

#pragma force_active on
// sorts the items of a tab by their place in the item data, those with fewer uses first. it sorts both halves and
// merges them
void ItemListSortTab(SlotList *LIST, Less_8014304C LESS) {
  SortNode *LAST;
  u16 SECOND_INDEX;
  SortNode *MIDDLE;
  SortNode *FIRST;
  register SortedItem *FIRST_ITEM;
  SortNode *DEAD;
  SortedSlot *FIRST_SLOT;
  SortedSlot *SECOND_SLOT;
  u32 i;
  u8 FIRST_USES;
  SortedItem *SECOND_ITEM;
  u8 SECOND_USES;
  SortNode *SECOND;
  SlotList REST;
  u8 SWAPPED;
  u16 FIRST_INDEX;
  SortNode *LEFT_LAST;
  SortNode *LEFT;
  u32 HALF;

  switch (LIST->COUNT) {
  case 2:
    FIRST = LIST->END.NEXT;
    SECOND = FIRST->NEXT;
    FIRST_SLOT = FIRST->SLOT;
    SECOND_SLOT = SECOND->SLOT;
    FIRST_ITEM = FIRST_SLOT->ITEM;
#ifdef __MWERKS__
    asm { mr FIRST_ITEM, FIRST_ITEM }
#endif
    SECOND_ITEM = SECOND_SLOT->ITEM;
    FIRST_INDEX = FIRST_ITEM->INDEX;
    SECOND_INDEX = SECOND_ITEM->INDEX;
    if (SECOND_INDEX == FIRST_INDEX) {
      FIRST_USES = FIRST_SLOT->USES;
      SECOND_USES = SECOND_SLOT->USES;
      if (SECOND_USES != FIRST_USES) {
        SWAPPED = SECOND_USES < FIRST_USES;
      } else {
        SWAPPED = SECOND_SLOT < FIRST_SLOT;
      }
    } else {
      SWAPPED = SECOND_INDEX < FIRST_INDEX;
    }
    if (SWAPPED) {
      turn_around(FIRST);
      turn_around(SECOND);
      swap(&LIST->END.PREV, &LIST->END.NEXT);
    }
  case 0:
  case 1:
    return;
  default:
  HALF = LIST->COUNT / 2;
  MIDDLE = LIST->END.NEXT;
  for (i = HALF; i != 0; i--) {
    MIDDLE = MIDDLE->NEXT;
  }
  ListInit(&REST);
  // the second half moves to a list of its own
  LAST = LIST->END.PREV;
  MIDDLE->PREV->NEXT = LAST->NEXT;
  LAST->NEXT->PREV = MIDDLE->PREV;
  REST.END.PREV->NEXT = MIDDLE;
  MIDDLE->PREV = REST.END.PREV;
  REST.END.PREV = LAST;
  LAST->NEXT = &REST.END;
  REST.COUNT = LIST->COUNT - HALF;
  LIST->COUNT = HALF;
  ItemListSortTab(LIST, LESS);
  ItemListSortTab(&REST, LESS);
  ItemListMerge(LIST, &REST, LESS);
  // the destructor of that list, it is empty after the merge
  LEFT = REST.END.NEXT;
  if (LEFT != &REST.END) {
    LEFT_LAST = REST.END.PREV;
    LEFT->PREV->NEXT = LEFT_LAST->NEXT;
    LEFT_LAST->NEXT->PREV = LEFT->PREV;
    while (LEFT != &REST.END) {
      DEAD = LEFT;
      LEFT = LEFT->NEXT;
      __dl__FPv(DEAD);
      REST.COUNT--;
    }
  }
  }
}
#pragma pop

/* tu file ListGetEnd */
#pragma push
#pragma force_active on
// the end node of a list
Link *ListGetEnd(LinkList *LIST) {
  return &LIST->END;
}
#pragma pop

/* tu file ListGetCountRef */
#pragma push
#pragma force_active on
// the count of a list, by its address
u32 *ListGetCountRef(u32 *COUNT) {
  return COUNT;
}
#pragma pop

/* tu file ListGetAllocator */
#pragma push
#pragma force_active on
// the allocator of a list, which is the list itself
LinkList *ListGetAllocator(LinkList *LIST) {
  return LIST;
}
#pragma pop

/* tu file ItemListEraseEntries */
#pragma push
PORT_C_END
#pragma cplusplus on

struct TabToClear {
  u32 COUNT;
  Link END;
};

#pragma force_active on
// takes the nodes from FIRST up to LAST out of a tab and frees them
extern "C" LinkIter ItemListEraseEntries(TabToClear *TAB, LinkIter FIRST, LinkIter LAST) {
  if (FIRST.n == LAST.n) {
    return LAST;
  }
  Link *BEFORE = LAST.n->PREV;
  FIRST.n->PREV->NEXT = BEFORE->NEXT;
  BEFORE->NEXT->PREV = FIRST.n->PREV;
  while (FIRST.n != LAST.n) {
    Link *DEAD = FIRST.n;
    FIRST.n = DEAD->NEXT;
    (*(void (*)(Link *NODE))&__dl__FPv)(DEAD);
    TAB->COUNT--;
  }
  return LAST;
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemListEraseEntry */
#pragma push
#pragma force_active on
// takes a node out of a tab and frees it, the result is the one behind it
void ItemListEraseEntry(PlainIter *NEXT, s32 *COUNT, PlainIter POSITION) {
  Rec801455E4D1 *NODE = POSITION.n;
  POSITION.n = NODE->next;
  NODE->prev->next = NODE->next;
  NODE->next->prev = NODE->prev;
  __dl__FPv(NODE);
  (*COUNT)--;
  *NEXT = POSITION;
}
#pragma pop

/* tu file ItemListInsertEntry */
#pragma push
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on

inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }

struct It_8014304C {
  EntryNode *n;
};

extern "C" {
#ifdef PORT_GAME_SDK
int fprintf(void *STREAM, const char *FORMAT, ...);
void abort(void);
#endif
}

struct NodeAllocator {
  EntryNode *allocate() {
    EntryNode *NODE = (EntryNode *)(*(void *(*)(s32))&__nw__FUl)(sizeof(EntryNode));
    if (!NODE) {
      fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "Memory allocation failure");
      abort();
    }
    return NODE;
  }
};

// frees the node when it doesn't get as far as the list
struct Holder__25 {
  NodeAllocator *ALLOCATOR;
  EntryNode *NODE;
  Holder__25(NodeAllocator *FROM, EntryNode *HELD) : ALLOCATOR(FROM), NODE(HELD) {}
  ~Holder__25() {
    if (NODE) {
      __dl__FPv(NODE);
    }
  }
  EntryNode *release() {
    EntryNode *HELD = NODE;
    NODE = 0;
    return HELD;
  }
};

inline void link_before(EntryNode *POSITION, EntryNode *NODE) {
  POSITION->PREV->NEXT = NODE;
  NODE->PREV = POSITION->PREV;
  POSITION->PREV = NODE;
  NODE->NEXT = POSITION;
}

struct InsertList {
  s32 COUNT;
  NodeAllocator ALLOCATOR;
};

#pragma force_active on
extern "C" {
// puts an entry into a tab before POSITION
void ItemListInsertEntry(It_8014304C *INSERTED, InsertList *LIST, It_8014304C POSITION, const Val &ENTRY) {
  NodeAllocator *ALLOCATOR = &LIST->ALLOCATOR;
  Holder__25 HOLDER(ALLOCATOR, ALLOCATOR->allocate());
  EntryNode *NODE;

  new (&HOLDER.NODE->DATA) Val(ENTRY);
  link_before(POSITION.n, NODE = HOLDER.release());
  ++LIST->COUNT;
  INSERTED->n = NODE;
}
#pragma force_active off
}
#pragma pop
#ifndef __MWERKS__
void ItemGridEntries::append(ItemSlot *ITEM, Unit802BB9C4 *UNIT) {
  void *STORAGE = __nw__FUl(sizeof(ItemGridEntry));
  if (STORAGE == NULL) return;
  ItemGridEntry *ENTRY = new (STORAGE) ItemGridEntry;
  ENTRY->ITEM = ITEM;
  ENTRY->UNIT = UNIT;
  ENTRY->PREV = END.PREV;
  ENTRY->NEXT = &END;
  END.PREV->NEXT = ENTRY;
  END.PREV = ENTRY;
  COUNT++;
}

// the native comparator ends on the slot addresses (a pointer sized compare). the unit table (0x802BB9C4) lies below
// the convoy (0x8032A0AC), so a unit's item sorts before an equal convoy item. the host addresses of the two arrays
// have no fixed order, so a convoy slot ranks after every other slot and the address only orders slots inside one table
static s32 item_slot_rank(const ItemSlot *SLOT) {
  const uptr P = reinterpret_cast<uptr>(SLOT);
  return P >= reinterpret_cast<uptr>(&CONVOY_ITEMS[0]) && P < reinterpret_cast<uptr>(&CONVOY_ITEMS[200]) ? 1 : 0;
}

static bool item_grid_before(const ItemGridEntry &A, const ItemGridEntry &B) {
  if (A.ITEM->ITEM->uidx != B.ITEM->ITEM->uidx) return A.ITEM->ITEM->uidx < B.ITEM->ITEM->uidx;
  if (A.ITEM->USES != B.ITEM->USES) return A.ITEM->USES < B.ITEM->USES;
  const s32 RANK_A = item_slot_rank(A.ITEM);
  const s32 RANK_B = item_slot_rank(B.ITEM);
  if (RANK_A != RANK_B) return RANK_A < RANK_B;
  return reinterpret_cast<uptr>(A.ITEM) < reinterpret_cast<uptr>(B.ITEM);
}

void ItemGridEntries::sort() {
  Link *NODE = END.NEXT;
  while (NODE != &END) {
    Link *NEXT = NODE->NEXT;
    Link *AT = NODE->PREV;
    while (AT != &END && item_grid_before(*static_cast<ItemGridEntry *>(NODE),
                                          *static_cast<ItemGridEntry *>(AT))) {
      AT = AT->PREV;
    }
    if (AT != NODE->PREV) {
      NODE->PREV->NEXT = NEXT;
      NEXT->PREV = NODE->PREV;
      NODE->PREV = AT;
      NODE->NEXT = AT->NEXT;
      NODE->NEXT->PREV = NODE;
      AT->NEXT = NODE;
    }
    NODE = NEXT;
  }
}

void Ctor8017B60C::remove(ItemSlot *ITEM) {
  for (s32 i = 0; i < ITEM_TABS; ++i) {
    ItemGridEntries &LIST = LISTS[i];
    for (Link *NODE = LIST.END.NEXT; NODE != &LIST.END; NODE = NODE->NEXT) {
      ItemGridEntry *ENTRY = static_cast<ItemGridEntry *>(NODE);
      if (ENTRY->ITEM == ITEM) {
        erase_grid_entry(LIST, ENTRY);
        if ((u32)SELECTIONS[i] >= LIST.COUNT) SELECTIONS[i] = LIST.COUNT - 1;
        return;
      }
    }
  }
}

s16 Ctor8017B60C::slot_index(s32 TAB, const ItemSlot *ITEM) const {
  const ItemGridEntries &LIST = LISTS[TAB];
  s16 INDEX = 0;
  for (const Link *NODE = LIST.END.NEXT; NODE != &LIST.END; NODE = NODE->NEXT, ++INDEX) {
    if (static_cast<const ItemGridEntry *>(NODE)->ITEM == ITEM) return INDEX;
  }
  return -1;
}

ItemGridEntry *ItemGridEntries::at(s16 INDEX) {
  if (INDEX < 0 || (u32)INDEX >= COUNT) return NULL;
  Link *NODE = END.NEXT;
  for (s16 i = 0; i < INDEX; i++) NODE = NODE->NEXT;
  return static_cast<ItemGridEntry *>(NODE);
}

void Ctor8017B60C::append(ItemSlot *ITEM, Unit802BB9C4 *UNIT) {
  if (ITEM == NULL || ITEM->ITEM == NULL) return;
  const s32 TAB = item_tab(*ITEM);
  if (TAB >= 0 && TAB < ITEM_TABS) LISTS[TAB].append(ITEM, UNIT);
}

s32 ItemGridTabWindow::item_tab(ItemSlot &ITEM) {
  return ItemListTabOf(this, &ITEM);
}

void Ctor8017B60C::append_unit(Unit802BB9C4 *UNIT) {
  for (s32 ROW = 0; ROW < 8; ROW += 4) {
    for (s32 i = ROW; i < ROW + 4 && UNIT->ITEMS[i].ITEM != NULL; i++) {
      append(&UNIT->ITEMS[i], UNIT);
    }
  }
}

void Ctor8017B60C::append_group(s32 GROUP) {
  for (Unit802BB9C4 *UNIT = static_cast<Unit802BB9C4 *>(lbl_802D4744[GROUP].first);
       UNIT != NULL; UNIT = UNIT->NEXT) {
    append_unit(UNIT);
  }
}

void Ctor8017B60C::append_convoy() {
  for (s32 i = 0; i < 200; i++) {
    append(&CONVOY_ITEMS[i], NULL);
  }
}

void Ctor8017B60C::sort() {
  for (s32 i = 0; i < ITEM_TABS; i++) LISTS[i].sort();
}

ItemGridEntry *Ctor8017B60C::selection() {
  const s32 TAB = selected_tab();
  return LISTS[TAB].at(SELECTIONS[TAB]);
}

void Ctor8017B60C::select_index(s16 INDEX) {
  const s32 TAB = selected_tab();
  const u32 COUNT = LISTS[TAB].COUNT;
  s16 &TOP = SCROLL_ROWS[TAB];
  // native compares the index against the unsigned count, so -1 picks the last entry
  if ((u32)INDEX > COUNT - 1) INDEX = COUNT - 1;
  if (INDEX < 0) INDEX = 0;
  SELECTIONS[TAB] = INDEX;
  if (COUNT <= VISIBLE_ROWS) TOP = 0;
  else if (COUNT - INDEX < VISIBLE_ROWS) TOP = COUNT - VISIBLE_ROWS;
  else if (TOP >= INDEX || INDEX - TOP >= VISIBLE_ROWS - 1) TOP = INDEX ? INDEX - 1 : 0;
}

CtorSize Ctor8017B60C::selection_position() const {
  const s32 TAB = selected_tab();
  return client_position(CtorSize{ITEMS_X, (s16)(ITEMS_Y + (SELECTIONS[TAB] - SCROLL_ROWS[TAB]) * 32)});
}
#endif
PORT_C_BEGIN
#pragma pop
#pragma push
#pragma force_active on
#ifdef __MWERKS__
PORT_SECTION(".data") void *lbl_8029C448[21] = {(void *)0x00000000, (void *)0x00000000, (void *)&SecondhandGridDestroy, (void *)&WindowFindChild, (void *)&WindowSetOrigin, (void *)&WindowSetClientOrigin, (void *)&ItemListDraw, (void *)&ItemListDrawCursor, (void *)&ItemListMoveCursor, (void *)&ItemListInput, (void *)&ItemListLayOut, (void *)&ItemListSelectTab, (void *)&ItemListSelectedTab, (void *)&ItemListRestoreTab, (void *)&ItemListTabOf, (void *)&ItemListCursorPosition, (void *)&ItemListCanPick, (void *)&SecondhandGridDrawItem, (void *)&ItemListDrawRowPanel, (void *)&ItemListDrawFrame, (void *)&ItemListPageFlip};
#endif
#pragma pop

#pragma push
#pragma force_active on
#ifdef __MWERKS__
PORT_SECTION(".data") void * lbl_8029C49C[21] = {(void *)0x00000000, (void *)0x00000000, (void *)&ItemListDestroy, (void *)&WindowFindChild, (void *)&WindowSetOrigin, (void *)&WindowSetClientOrigin, (void *)&ItemListDraw, (void *)&ItemListDrawCursor, (void *)&ItemListMoveCursor, (void *)&ItemListInput, (void *)&ItemListLayOut, (void *)&ItemListSelectTab, (void *)&ItemListSelectedTab, (void *)&ItemListRestoreTab, (void *)&ItemListTabOf, (void *)&ItemListCursorPosition, (void *)&ItemListCanPick, (void *)&ItemListDrawItem, (void *)&ItemListDrawRowPanel, (void *)&ItemListDrawFrame, (void *)&ItemListPageFlip};
#endif
#pragma pop
PORT_C_END
