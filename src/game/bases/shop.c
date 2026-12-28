#include "game/byte_pointer_vtbl.h"
#include "game/bases/bases_window_vtbl.h"
#include "game/bases/help_line_vtbl.h"
#include "game/native_vtbl.h"
#include "game/system/proc_record.h"
#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/event_functions.h"
#include "game/proto/event_functions_apart_2.h"
#include "game/proto/menu.h"
#include "game/menu/prompt_menu.h"
#include "game/menu/menu_prompts.h"
#include "game/proto/item_accessors.h"
#include "game/proto/window_find.h"
#include "game/proto/window_slides.h"
#ifndef __MWERKS__
#include "game/bases/support_unit_window.h"
#include "game/menu/ui_constructors.h"
#include "game/bases/bases_help_window.h"
#endif
#include "game/bases/shop_ids.h"
#include "game/unit/unit_ids.h"
#include "game/event/event_pad.h"
#include "game/bases/bag_vtables.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/game_new.h"
#include "game/bases/bases_work.h"
#include "game/bases/roster_window.h"
#ifdef __MWERKS__
typedef Win8029C298 ShopPositionWindow;
#else
typedef V8029C298 ShopPositionWindow;
typedef Ctor8016A5D8 ShopBuyerWindow;
#endif
PORT_C_BEGIN
#include "game/proto/shop.h"
#include "game/proto/prompt.h"
#include "game/proto/text_functions.h"
#include "game/proto/proc.h"
#include "game/proto/help_window.h"
#include "game/proto/army.h"
#include "game/proto/unit_add_item.h"
#include "game/proto/tex_db.h"
#include "game/proto/unit_summary.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bases_main.h"
#include "game/proto/outfit.h"
#include "game/item/item_record.h"
#include "game/unit/unit_record.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/menu/help_window_record.h"
#include "game/bases/shop_grid_vtbl.h"
#include "game/unit/unit_lists.h"
#include "game/item/convoy_items.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"
#pragma force_active off
#include "game/list_link.h"
// a place in the list of what the shop sells
typedef struct It__1 {
  LinkData *n;
} It__1;
void ShopStockErase(It__1 *RESULT, s32 *COUNT, It__1 FIRST, It__1 LAST);
#pragma push
PORT_C_END
#pragma cplusplus on
#include "game/bases/roster_window.h"
#include "game/bases/bases_help_window.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"
#include "game/proto/shop.h"
struct Iter;
struct Val;
extern "C" {
void ShopStockInsert(Iter *RESULT, LinkList *LIST, Iter *PLACE, const Val *VALUE);
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemShopOpen */
/* tu file ArmoryOpen */
/* tu file ShopDraw */
/* tu file ShopClose */
/* tu file ShopLeaveWait */
/* tu file ShopSayGoodbye */
/* tu file ShopUnitListClosed */
/* tu file ShopStatusClosed */
/* tu file ShopResume */
/* tu file ShopConvoyFull */
/* tu file ShopLaguz */
/* tu file ShopBagFull */
/* tu file ShopNoMoney */
/* tu file ShopBought */
/* tu file ShopTakeConvoyAnswer */
/* tu file ShopAskConvoy */
/* tu file ShopConfirmConvoy */
/* tu file ShopTakeUnitAnswer */
/* tu file ShopAskUnit */
/* tu file ShopConfirmUnit */
/* tu file ShopChooseBuyer */
/* tu file ShopShowBuyers */
/* tu file ShopMakeBuyers */
/* tu file ShopHideItems */
/* tu file ShopTakeItemAnswer */
/* tu file ShopAskItem */
/* tu file ShopChooseItem */
/* tu file ShopShowItems */
/* tu file ShopWelcome */
/* tu file ShopInit */
/* tu file BagShopItemsNew */
/* tu file __ct__12Ctor80195C0CFlll */
/* tu file BagShopItemsDestroy */
/* tu file __ct__9V8029BAD0FRC3PosRC3Posl */
/* tu file ShopGridNew */
#pragma push
extern char lbl_802839D0[];
static const u32 lbl_803791C0__raw = 0x3F800000;
#define lbl_803791C0 (*(const f32 *)&lbl_803791C0__raw)
static void SEED_ONE(const void **OUT) {
  OUT[0] = &lbl_803791C0__raw;
}
void ShopLeaveWait(Proc802B0BB8 *PROC);
void ShopSayGoodbye(BasesWeaponShopProc *PROC);
void ShopResume(BasesWeaponShopProc *PROC);
void ShopConvoyFull(BasesWeaponShopProc *PROC);
void ShopLaguz(BasesWeaponShopProc *PROC);
void ShopBagFull(BasesWeaponShopProc *PROC);
void ShopNoMoney(BasesWeaponShopProc *PROC);
void ShopTakeConvoyAnswer(BasesWeaponShopProc *PROC);
void ShopAskConvoy(BasesWeaponShopProc *PROC);
void ShopTakeUnitAnswer(BasesWeaponShopProc *PROC);
void ShopAskUnit(BasesWeaponShopProc *PROC);
void ShopHideItems(BasesWeaponShopProc *PROC);
void ShopTakeItemAnswer(BasesWeaponShopProc *PROC);
void ShopAskItem(BasesWeaponShopProc *PROC);
void ShopWelcome(BasesWeaponShopProc *PROC);
void *BagShopItemsDestroy(u8 *OBJECT, s16 DELETES);

// strings of this file by their distance in the pool, the messages are in lbl_802A0570 and lbl_802A05D0
#define SFX_OK (lbl_802839D0 + 0x4AC)
#define SFX_SELECT (lbl_802839D0 + 0x4BC)
#define SFX_CANCEL (lbl_802839D0 + 0x4DE)
#define SFX_MISS (lbl_802839D0 + 0x501)
// why the convoy can't be chosen
#define MH_NO_CONVOY (lbl_802839D0 + 0x4CC)
#define MMM_BUY (lbl_802839D0 + 0x4EE)
#define MMM_DENIAL (lbl_802839D0 + 0x4F6)
#define IID_SILVERCARD (lbl_802839D0 + 0x510)

// windows slide in from the right edge and out to it
#define OFF_SCREEN 0x260

static inline void set_shop_help(BasesWeaponShopProc *PROC, const char *KEY) {
  struct V8029C298 *HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, KEY);
  }
}

static inline u32 pressed_buttons(void) {
  return PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
}

// the message id of an item, 0 for an empty slot
static inline sptr item_id(const ItemSlot *SLOT) {
  return SLOT->ITEM != NULL ? (sptr)SLOT->ITEM->name : 0;
}

/* tu file ItemShopOpen */
/* tu file ArmoryOpen */
#pragma push
/* tu file ItemShopOpen */
#pragma push
PORT_C_END
#pragma cplusplus on

#include "game/list_link.h"
typedef LinkIt<Link> It_80192EE0;
struct List;

extern "C" {
ItemSlot *ItemSlotConstruct(ItemSlot *SLOT);
s32 ItemSlotSetByIID(ItemSlot *SLOT, void *IID);
ItemSlot *ItemSlotDestroy(ItemSlot *SLOT, s16 DELETES);
}

#ifdef __MWERKS__
struct Str {
  ItemSlot SLOT;
  Str() { ItemSlotConstruct((ItemSlot *)this); }
  ~Str() { ItemSlotDestroy((ItemSlot *)this, -1); }
};
typedef Str WeaponItemSlot;
#else
struct WeaponItemSlot {
  ItemSlot SLOT;
  WeaponItemSlot() { ItemSlotConstruct(&SLOT); }
  ~WeaponItemSlot() { ItemSlotDestroy(&SLOT, -1); }
};
struct Val {
  ItemSlot SLOT;
};

struct WeaponItemNode {
  WeaponItemNode *prev;
  WeaponItemNode *next;
  Val val;
};
#endif

#ifndef __MWERKS__
static void appendWeaponItem(LinkList *LIST, const ItemSlot &ITEM);

static void clearWeaponItems(LinkList *LIST) {
  It__1 RESULT;
  It__1 FIRST = { (LinkData *)LIST->END.NEXT };
  It__1 LAST = { (LinkData *)&LIST->END };
  ShopStockErase(&RESULT, (s32 *)&LIST->COUNT, FIRST, LAST);
}
#endif

struct List {
  u32 COUNT;
  Link END;
#ifdef __MWERKS__
  void clear() { Link *LAST = &END; (*(It_80192EE0 (*)(List *LIST, It_80192EE0 FIRST, It_80192EE0 LAST))&ShopStockErase)(this, It_80192EE0(LAST->NEXT), It_80192EE0(LAST)); }
  void push_back(const WeaponItemSlot &ITEM) { (*(It_80192EE0 (*)(List *LIST, It_80192EE0 PLACE, const WeaponItemSlot &VALUE))&ShopStockInsert)(this, It_80192EE0(&END), ITEM); }
#else
  void clear() { clearWeaponItems((LinkList *)this); }
  void push_back(const WeaponItemSlot &ITEM) { appendWeaponItem((LinkList *)this, ITEM.SLOT); }
#endif
};

extern "C" {
#include "game/bases/bases_work.h"
void ShopDraw(BasesListProc *PROC);
void ShopClose(BasesWeaponShopProc *);

void ShopUnitListClosed(BasesWeaponShopProc *);
void ShopStatusClosed(BasesWeaponShopProc *);

void ShopBought(BasesWeaponShopProc *PROC);

void ShopConfirmConvoy(BasesWeaponShopProc *);

void ShopConfirmUnit(BasesWeaponShopProc *PROC);
void ShopChooseBuyer(BasesWeaponShopProc *);
void ShopShowBuyers(BasesWeaponShopProc *);
void ShopMakeBuyers(BasesWeaponShopProc *OWNER);

#ifdef __MWERKS__
void ShopChooseItem(BasesWeaponShopProc *);
#else
void ShopChooseItem(BasesWeaponShopProc *OWNER);
#endif
void ShopShowItems(BasesWeaponShopProc *);

void ShopInit(BasesWeaponShopProc *);
}
static ProcWord lbl_802A03C0[96] = {
  0x00002003, (ProcWord)(lbl_802839D0 + 0x1D), 0x00012103, 0,
  0x00002004, (ProcWord)&ShopClose, 0x0000100A, 0x00002005,
  (ProcWord)&ShopDraw, 0x00022103, 0x000000C8, 0x00001001,
  0x0000200F, (ProcWord)&ShopInit, 0x00011001, 0x0000200F,
  (ProcWord)&ShopWelcome, 0x00001104, 0x00021001, 0x0000200F,
  (ProcWord)&ShopShowItems, 0x00031001, 0x0000201A, (ProcWord)&ShopChooseItem,
  0x0000200F, (ProcWord)&ShopAskItem, 0x0000200F, (ProcWord)&ShopTakeItemAnswer,
  0x00041001, 0x0000200F, (ProcWord)&ShopHideItems, 0x00051001,
  0x0000200F, (ProcWord)&ShopMakeBuyers, 0x00061001, 0x0000200F,
  (ProcWord)&ShopShowBuyers, 0x00071001, 0x0000201A, (ProcWord)&ShopChooseBuyer,
  0x00091001, 0x0000200F, (ProcWord)&ShopConfirmUnit, 0x0000200F,
  (ProcWord)&ShopAskUnit, 0x0000200F, (ProcWord)&ShopTakeUnitAnswer, 0x0008100C,
  0x000A1001, 0x0000200F, (ProcWord)&ShopConfirmConvoy, 0x0000200F,
  (ProcWord)&ShopAskConvoy, 0x0000200F, (ProcWord)&ShopTakeConvoyAnswer, 0x0008100C,
  0x00081001, 0x0000200F, (ProcWord)&ShopBought, 0x0003100C,
  0x000F1001, 0x0000200F, (ProcWord)&ShopStatusClosed, 0x00001104,
  0x0000200F, (ProcWord)&ShopResume, 0x000F100C, 0x00101001,
  0x0000200F, (ProcWord)&ShopUnitListClosed, 0x0010100C, 0x000B1001,
  0x0000201A, (ProcWord)&ShopNoMoney, 0x0002100C, 0x000C1001,
  0x0000201A, (ProcWord)&ShopBagFull, 0x0006100C, 0x000D1001,
  0x0000201A, (ProcWord)&ShopLaguz, 0x0006100C, 0x000E1001,
  0x0000201A, (ProcWord)&ShopConvoyFull, 0x0006100C, 0x00111001,
  0x0000200F, (ProcWord)&ShopSayGoodbye, 0x0000201A, (ProcWord)&ShopLeaveWait,
  0x00032102, 0x000000C8, 0x00001104, 0,
};
// what they sell when a chapter has no list of its own, first the armory: the iron weapons and the light tomes
static char * lbl_802A0540[9] = {
  (char *)(lbl_802839D0 + 0x35), (char *)(lbl_802839D0 + 0x43), (char *)(lbl_802839D0 + 0x51), (char *)(lbl_802839D0 + 0x5D),
  (char *)(lbl_802839D0 + 0x69), (char *)(lbl_802839D0 + 0x72), (char *)(lbl_802839D0 + 0x7B), (char *)(lbl_802839D0 + 0x87),
  0,
};
// the item shop: a heal staff and a vulnerary
static char * lbl_802A0564[3] = {
  (char *)(lbl_802839D0 + 0x95), (char *)(lbl_802839D0 + 0x9E), 0,
};
// the messages of ShopText, MESS_WSHOP_ for the armory and MESS_ISHOP_ for the item shop
static char * lbl_802A0570[24] = {
  (char *)(lbl_802839D0 + 0xAC), (char *)(lbl_802839D0 + 0xBC), (char *)(lbl_802839D0 + 0xCF), (char *)(lbl_802839D0 + 0xE8),
  (char *)(lbl_802839D0 + 0x100), (char *)(lbl_802839D0 + 0x117), (char *)(lbl_802839D0 + 0x12B), (char *)(lbl_802839D0 + 0x147),
  (char *)(lbl_802839D0 + 0x160), (char *)(lbl_802839D0 + 0x176), (char *)(lbl_802839D0 + 0x191), (char *)(lbl_802839D0 + 0x1A7),
  (char *)(lbl_802839D0 + 0x1C2), (char *)(lbl_802839D0 + 0x1D7), (char *)(lbl_802839D0 + 0x1F1), (char *)(lbl_802839D0 + 0x205),
  (char *)(lbl_802839D0 + 0x21E), (char *)(lbl_802839D0 + 0x230), (char *)(lbl_802839D0 + 0x242), (char *)(lbl_802839D0 + 0x254),
  (char *)(lbl_802839D0 + 0x266), (char *)(lbl_802839D0 + 0x278), (char *)(lbl_802839D0 + 0x28A), (char *)(lbl_802839D0 + 0x29C),
};
static char * lbl_802A05D0[49] = {
  (char *)(lbl_802839D0 + 0x2AC), (char *)(lbl_802839D0 + 0x2BC), (char *)(lbl_802839D0 + 0x2CF), (char *)(lbl_802839D0 + 0x2E8),
  (char *)(lbl_802839D0 + 0x300), (char *)(lbl_802839D0 + 0x317), (char *)(lbl_802839D0 + 0x32B), (char *)(lbl_802839D0 + 0x347),
  (char *)(lbl_802839D0 + 0x360), (char *)(lbl_802839D0 + 0x376), (char *)(lbl_802839D0 + 0x391), (char *)(lbl_802839D0 + 0x3A7),
  (char *)(lbl_802839D0 + 0x3C2), (char *)(lbl_802839D0 + 0x3D7), (char *)(lbl_802839D0 + 0x3F1), (char *)(lbl_802839D0 + 0x405),
  (char *)(lbl_802839D0 + 0x41E), (char *)(lbl_802839D0 + 0x430), (char *)(lbl_802839D0 + 0x442), (char *)(lbl_802839D0 + 0x454),
  (char *)(lbl_802839D0 + 0x466), (char *)(lbl_802839D0 + 0x478), (char *)(lbl_802839D0 + 0x48A), (char *)(lbl_802839D0 + 0x49C),
  0, 0, 0, 0,
  0, 0, 0, 0,
  0, 0, 0, 0,
  0, 0, 0, 0,
  0, 0, 0, 0,
  0, 0, 0, 0,
  0,
};

// on x64 a size_t placement argument would match the sized operator delete, so the host passes the parent pointer
typedef Proc802B0BB8 *MenuParent80192EE0;
struct Menu80192EE0 {
  BasesWeaponShopProc P;
  static void *operator new(PORT_SIZE_T SIZE, MenuParent80192EE0 PARENT) {
    if (PARENT != 0) return ProcStartBlocking(lbl_802A03C0, PARENT);
    return ProcStart(lbl_802A03C0, PARENT);
  }
  Menu80192EE0() {
    WindowListInit(BASES_LIST_OF(&P));
    LinkListInit(&P.W.ITEMS);
    P.W.WINDOWS[SHOP_GRID] = 0;
    P.W.WINDOWS[SHOP_BUYERS] = 0;
    P.W.WINDOWS[SHOP_BAG] = 0;
    P.W.WINDOWS[SHOP_CONVOY] = 0;
    P.W.KIND = SHOP_ARMORY;
    P.W.PRICE_FACTOR = lbl_803791C0;
    P.W.TEXTS = 0;
  }
};

static inline void set_kind(BasesWeaponShopProc *PROC, u8 KIND) {
  switch (PROC->W.KIND = KIND) {
  case SHOP_ARMORY:
    PROC->W.TEXTS = lbl_802A0570;
    break;
  case SHOP_ITEMS:
    PROC->W.TEXTS = lbl_802A05D0;
    break;
  }
}

#ifdef __MWERKS__
typedef ShopChapterItemName *ShopStockCursor;
#else
struct ShopStockCursor {
  ShopChapterItemName *MODULE;
  char **BUILTIN;

  char *operator*() const {
    return MODULE != NULL ? PORT_BPTR(char, *MODULE) : *BUILTIN;
  }

  void operator++() {
    if (MODULE != NULL) {
      ++MODULE;
    } else {
      ++BUILTIN;
    }
  }
};
#endif

// STOCK has the ids of what the chapter sells, NULL for the usual things
static inline void init_shop(BasesWeaponShopProc *PROC, u8 KIND, ShopChapterItemName *STOCK) {
  set_kind(PROC, KIND);
  ((List *)&PROC->W.ITEMS)->clear();
#ifdef __MWERKS__
  WeaponItemSlot ITEM;
  ShopStockCursor CURSOR = STOCK;
  if (CURSOR == NULL) {
    CURSOR = lbl_802A0564;
    if (PROC->W.KIND == SHOP_ARMORY) {
      CURSOR = lbl_802A0540;
    }
  }
#else
  WeaponItemSlot ITEM;
  ShopStockCursor CURSOR = {STOCK, PROC->W.KIND == SHOP_ARMORY ? lbl_802A0540 : lbl_802A0564};
#endif
  for (; *CURSOR != NULL; ++CURSOR) {
    ItemSlotSetByIID(&ITEM.SLOT, *CURSOR);
    ((List *)&PROC->W.ITEMS)->push_back(ITEM);
  }
}
#pragma force_active on
// opens the item shop
extern "C" Menu80192EE0 *ItemShopOpen(uptr PARENT, ShopChapterItemName *STOCK) {
  Menu80192EE0 *SHOP = new ((MenuParent80192EE0)PARENT) Menu80192EE0;
  init_shop(&SHOP->P, SHOP_ITEMS, STOCK);
  return SHOP;
}
#pragma pop
PORT_C_BEGIN

/* tu file ArmoryOpen */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// opens the armory
extern "C" Menu80192EE0 *ArmoryOpen(uptr PARENT, ShopChapterItemName *STOCK) {
  Menu80192EE0 *SHOP = new ((MenuParent80192EE0)PARENT) Menu80192EE0;
  init_shop(&SHOP->P, SHOP_ARMORY, STOCK);
  return SHOP;
}
#pragma pop
PORT_C_BEGIN

#include "game/menu/window_slots.h"
extern char BagShopDraw[];
extern char BagShopDrawCursor[];
extern char BagMoveCursor[];
extern char BagInput[];
PORT_C_ENTRY void BagShopLayout(void *OBJECT);
s32 BagShopItemsGap(void);
extern char BagShopCursorPosition[];
extern char BagShopSetUnit[];
extern char BagCanPick[];
void BagDrawItem(void *BAG, s32 X, s32 Y, s32 Z, ItemSlot *SLOT, s32 CAN_PICK);
void BagDrawRowPanel(void *BAG, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s32 HAS_INPUT);
#pragma force_active on
#ifdef __MWERKS__
// the table of ShopItemWindow, the bag with the half for items
PORT_SECTION(".data") void * lbl_802A0694[21] = {(void *)0x00000000, (void *)0x00000000, (void *)&BagShopItemsDestroy, (void *)&WindowFindChild, (void *)&WindowSetOrigin, (void *)&WindowSetClientOrigin, (void *)&BagShopDraw, (void *)&BagShopDrawCursor, (void *)&BagMoveCursor, (void *)&BagInput, (void *)&BagShopLayout, (void *)&BagShopItemsGap, (void *)&BagShopCursorPosition, (void *)&BagShopSetUnit, (void *)&BagCanPick, (void *)&BagDrawItem, (void *)&BagDrawRowPanel, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000};
#endif
#pragma pop

/* tu file ShopDraw */
#pragma push
#include "game/bases/bases_work.h"
void WindowsDraw(BasesListProc *PROC);

#pragma force_active on
// draws the shop on every tick
void ShopDraw(BasesListProc *PROC) {
  WindowsDraw(PROC);
}
#pragma pop

/* tu file ShopClose */
#pragma push
PORT_C_END
#pragma cplusplus on
extern "C" {
#include "game/event/talk_state.h"
}
static inline void release_shop_window(void *&WINDOW) {
  if (WINDOW) {
    V80299D84 *HELD = (V80299D84 *)WINDOW;
    if (--HELD->REFERENCES == 0) delete HELD;
    WINDOW = 0;
  }
}
// the destructor of the list and of the two classes below it
inline void clear_nodes(LinkList *LIST) {
  if (LIST != NULL) {
#ifdef __MWERKS__
    Link *LAST = &LIST->END;
    (*(It_80192EE0 (*)(LinkList *LIST, It_80192EE0 FIRST, It_80192EE0 LAST))&(*(It_80192EE0 (*)(LinkList *LIST, It_80192EE0 FIRST, It_80192EE0 LAST))&ShopStockErase))(LIST, It_80192EE0(LAST->NEXT), It_80192EE0(LAST));
#else
    clearWeaponItems(LIST);
#endif
  }
}
inline void destroy_base_list(LinkList *LIST) { if (LIST != NULL) clear_nodes(LIST); }
inline void destroy_list(LinkList *LIST) { if (LIST != NULL) destroy_base_list(LIST); }

#pragma force_active on
// the end of a shop
extern "C" void ShopClose(BasesWeaponShopProc *PROC) {
  BasesWeaponShopProc *SHOP = PROC;
  TALK_STATE[0] &= ~0x10;
  if (PROC != NULL) {
    release_shop_window(SHOP->W.WINDOWS[SHOP_GRID]);
    release_shop_window(SHOP->W.WINDOWS[SHOP_BUYERS]);
    release_shop_window(SHOP->W.WINDOWS[SHOP_BAG]);
    release_shop_window(SHOP->W.WINDOWS[SHOP_CONVOY]);
    destroy_list(&SHOP->W.ITEMS);
    WindowListDestroy((ElemListObj *)PROC, 0);
  }
}
#pragma pop
PORT_C_BEGIN

/* tu file ShopLeaveWait */
#pragma push
#pragma force_active on
// waits for a or b before the shop closes
void ShopLeaveWait(Proc802B0BB8 *PROC) {
  if (!event_has_input()) {
    if (pressed_buttons() & (PAD_KEY_A | PAD_KEY_B)) {
      SFXPlay(SFX_OK, 0x64);
      ProcWake(PROC);
    }
  }
}
#pragma pop

/* tu file ShopSayGoodbye */
#pragma push
#pragma force_active on
// the shop says goodbye
void ShopSayGoodbye(BasesWeaponShopProc *PROC) {
  TalkContinueForScript(PROC->W.TEXTS[SHOP_THANKS]);
  set_shop_help(PROC, PROC->W.TEXTS[SHOP_HELP_THANKS]);
}
#pragma pop

/* tu file ShopUnitListClosed */
#pragma push
PORT_C_END
#pragma cplusplus on

#include "game/vslots.h"

#include "game/bases/support_unit_window.h"
#ifdef __MWERKS__
typedef Ctor8016A5D8 ShopBuyerWindow;
#endif
#include "game/menu/ui_constructors.h"
#pragma force_active on
// back from the unit list: the hand goes to the unit that was picked there
extern "C" void ShopUnitListClosed(BasesWeaponShopProc *PROC) {
  void *BUYERS;
  Ctor80195C0C *BAG;

  BUYERS = PROC->W.WINDOWS[SHOP_BUYERS];
  BAG = static_cast<Ctor80195C0C *>(WindowFind(BASES_LIST_OF(PROC), SHOP_BAG_ID, 0));
  RosterSelectUnit(static_cast<Ctor8016A5D8 *>(BUYERS), static_cast<const Unit802BB9C4 *>(lbl_8033A708.LIST_UNIT));
  BAG->set_unit(RosterSelectedUnit(static_cast<Ctor8016A5D8 *>(BUYERS)));
  ProcGoto(PROC_OF(PROC), PROC->W.RESUME_LABEL);
}
#pragma pop
PORT_C_BEGIN

/* tu file ShopStatusClosed */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma force_active on
// back from the status screen, which can go to another unit too
extern "C" void ShopStatusClosed(BasesWeaponShopProc *PROC) {
  void *BUYERS = PROC->W.WINDOWS[SHOP_BUYERS];
  Ctor80195C0C *BAG = static_cast<Ctor80195C0C *>(WindowFind(BASES_LIST_OF(PROC), SHOP_BAG_ID, 0));
  RosterSelectUnit(static_cast<Ctor8016A5D8 *>(BUYERS), static_cast<const Unit802BB9C4 *>(lbl_8033A708.STATUS_UNIT));
  BAG->set_unit(RosterSelectedUnit(static_cast<Ctor8016A5D8 *>(BUYERS)));
}
#pragma pop
PORT_C_BEGIN

/* tu file ShopResume */
#pragma push
#pragma force_active on
void ShopResume(BasesWeaponShopProc *PROC) {
  ProcGoto(PROC_OF(PROC), PROC->W.RESUME_LABEL);
}
#pragma pop

/* tu file ShopConvoyFull */
#pragma push
#pragma force_active on
// waits after "the convoy is full"
void ShopConvoyFull(BasesWeaponShopProc *PROC) {
  WindowRaise(BASES_LIST_OF(PROC), (void *)(WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0)));
  if (!event_has_input()) {
    if (pressed_buttons() & (PAD_KEY_A | PAD_KEY_B)) {
      WindowRaise(BASES_LIST_OF(PROC), PROC->W.WINDOWS[SHOP_BUYERS]);
      TalkContinueForScript(PROC->W.TEXTS[SHOP_WHMAX_NG_NEXT]);
      SFXPlay(SFX_OK, 0x64);
      ProcWake(PROC_OF(PROC));
    }
  }
}
#pragma pop

/* tu file ShopLaguz */
#pragma push
#pragma force_active on
// waits after "a laguz can't use that"
void ShopLaguz(BasesWeaponShopProc *PROC) {
  WindowRaise(BASES_LIST_OF(PROC), (void *)(WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0)));
  if (!event_has_input()) {
    if (pressed_buttons() & (PAD_KEY_A | PAD_KEY_B)) {
      WindowRaise(BASES_LIST_OF(PROC), PROC->W.WINDOWS[SHOP_BUYERS]);
      TalkContinueForScript(PROC->W.TEXTS[SHOP_ANIMAL_NG_NEXT]);
      SFXPlay(SFX_OK, 0x64);
      ProcWake(PROC_OF(PROC));
    }
  }
}
#pragma pop

/* tu file ShopBagFull */
#pragma push
#pragma force_active on
// waits after "the bag is full"
void ShopBagFull(BasesWeaponShopProc *PROC) {
  WindowRaise(BASES_LIST_OF(PROC), (void *)(WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0)));
  if (!event_has_input()) {
    if (pressed_buttons() & (PAD_KEY_A | PAD_KEY_B)) {
      WindowRaise(BASES_LIST_OF(PROC), PROC->W.WINDOWS[SHOP_BUYERS]);
      TalkContinueForScript(PROC->W.TEXTS[SHOP_ITEMMAX_NG_NEXT]);
      SFXPlay(SFX_OK, 0x64);
      ProcWake(PROC_OF(PROC));
    }
  }
}
#pragma pop

/* tu file ShopNoMoney */
#pragma push
#pragma force_active on
// waits after "not enough gold"
void ShopNoMoney(BasesWeaponShopProc *PROC) {
  WindowRaise(BASES_LIST_OF(PROC), (void *)(WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0)));
  if (!event_has_input()) {
    if (pressed_buttons() & (PAD_KEY_A | PAD_KEY_B)) {
      WindowRaise(BASES_LIST_OF(PROC), PROC->W.WINDOWS[SHOP_GRID]);
      TalkContinueForScript(PROC->W.TEXTS[SHOP_NOMONEY_NG_NEXT]);
      SFXPlay(SFX_OK, 0x64);
      ProcWake(PROC_OF(PROC));
    }
  }
}
#pragma pop

/* tu file ShopBought */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on

#include "game/pos_xy.h"

static inline void slide_out(BasesWeaponShopProc *PROC, V8029C298 *WINDOW, const Pos &POSITION, s32 BLOCKING) {
  WindowSlideOut(PROC, WINDOW, &POSITION, BLOCKING);
}

static inline void slide(BasesWeaponShopProc *PROC, V8029C298 *WINDOW, const Pos &POSITION, s32 BLOCKING) {
  WindowSlide(PROC, WINDOW, &POSITION, BLOCKING);
}

static inline void slide_in(BasesWeaponShopProc *PROC, V8029C298 *WINDOW, const Pos &POSITION, s32 BLOCKING) {
  WindowSlideIn(PROC, WINDOW, &POSITION, BLOCKING);
}

#pragma force_active on
// after a purchase: the windows of the buyer go, and the list comes back
extern "C" void ShopBought(BasesWeaponShopProc *PROC) {
  V8029C298 *BUYERS;
  V8029C298 *ITEM;
  V8029C298 *SUMMARY;
  V8029C298 *BAG;
  V8029C298 *CONVOY;

  BUYERS = (V8029C298 *)PROC->W.WINDOWS[SHOP_BUYERS];
  ITEM = WindowFind(BASES_LIST_OF(PROC), SHOP_ITEM_ID, 0);
  SUMMARY = WindowFind(BASES_LIST_OF(PROC), SHOP_SUMMARY_ID, 0);
  BAG = WindowFind(BASES_LIST_OF(PROC), SHOP_BAG_ID, 0);
  CONVOY = WindowFind(BASES_LIST_OF(PROC), SHOP_CONVOY_ID, 0);
  WindowRemove(BASES_LIST_OF(PROC), BUYERS);
  slide_out(PROC, ITEM, Pos(OFF_SCREEN, ITEM->TOP), 0);
  if (SUMMARY != NULL) {
    slide_out(PROC, SUMMARY, Pos(OFF_SCREEN, SUMMARY->TOP), 0);
  }
  if (BAG != NULL) {
    slide_out(PROC, BAG, Pos(OFF_SCREEN, BAG->TOP), 0);
  }
  release_shop_window(PROC->W.WINDOWS[SHOP_BAG]);
  if (CONVOY != NULL) {
    slide_out(PROC, CONVOY, Pos(OFF_SCREEN, CONVOY->TOP), 0);
  }
  release_shop_window(PROC->W.WINDOWS[SHOP_CONVOY]);
  TalkContinueForScript(PROC->W.TEXTS[SHOP_ASK_OTHER_YES]);
  ShopShowItems(PROC);
  set_shop_help(PROC, PROC->W.TEXTS[SHOP_HELP_ITEMS]);
  ProcGoto(PROC_OF(PROC), SHOP_AT_CHOOSE_ITEM);
}
#pragma pop
PORT_C_BEGIN

/* tu file ShopTakeConvoyAnswer */
#pragma push
void BMSetMoney(Glb8033A708 *STATE, s32 MONEY);

u8 BMHasConvoy(Glb8033A708 *STATE);

#ifdef __MWERKS__
struct V802A0278;
struct V802A0384;
#else
PORT_C_ENTRY ItemRec *shop_stock_item(const V802A031C *WINDOW) {
  return WINDOW->SELECTED;
}

PORT_C_ENTRY Unit802BB9C4 *shop_detail_unit(const V802A0384 *WINDOW) {
  return WINDOW->UNIT;
}
#endif
PORT_C_END
#pragma cplusplus on

// the item that was picked in the list
#define PICKED_ITEM(PROC) ((ItemSlot *)((V802A0384 *)WindowFind(BASES_LIST_OF(PROC), SHOP_ITEM_ID, 0))->ITEM)

static inline void pay(BasesWeaponShopProc *PROC, s32 PRICE) {
  BMSetMoney(&lbl_8033A708, lbl_8033A708.GOLD - (s32)(PROC->W.PRICE_FACTOR * (f32)(s32)PRICE));
}

#pragma force_active on
// the answer for an item that goes to the convoy: pays and stores it, or goes back to the units
extern "C" void ShopTakeConvoyAnswer(BasesWeaponShopProc *PROC) {
  s32 PRICE;
  ShopBuyerWindow *BUYERS;
  ItemSlot *ITEM;
  V802A0278 *CONVOY;

  CONVOY = (V802A0278 *)PROC->W.WINDOWS[SHOP_CONVOY];
  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES:
    BUYERS = (ShopBuyerWindow *)PROC->W.WINDOWS[SHOP_BUYERS];
    ITEM = PICKED_ITEM(PROC);
    PRICE = ItemGetWorth(ITEM);
    pay(PROC, PRICE);
    if (BUYERS->SELECTED != ROSTER_CONVOY) {
      Unit802BB9C4 *UNIT = RosterSelectedUnit(BUYERS);
      UnitAddItem(UNIT, item_id(ITEM));
      return;
    }
    if (BMHasConvoy(&lbl_8033A708)) {
      ConvoyAddByIID(CONVOY_ITEMS, (char *)item_id(ITEM));
    }
    return;
  case PROMPT_NO:
    {
      Pos POSITION(CONVOY->LEFT, 0x108);
      WindowSlide(PROC, CONVOY, &POSITION, 0);
    }
    CONVOY->MODE = 1;
    TalkContinueForScript(PROC->W.TEXTS[SHOP_ASK_WHOM]);
    ShopShowBuyers(PROC);
    const char *KEY = PROC->W.TEXTS[SHOP_HELP_BUYERS];
    set_shop_help(PROC, KEY);
    ProcGoto(PROC_OF(PROC), SHOP_AT_CHOOSE_BUYER);
    break;
  }
}
#pragma pop
PORT_C_BEGIN

/* tu file ShopAskConvoy */
#pragma push
#pragma force_active on
// asks whether to send it to the convoy
void ShopAskConvoy(BasesWeaponShopProc *PROC) {
  port_open_shop_prompt(PROC_OF(PROC), NULL, NULL);
  set_shop_help(PROC, PROC->W.TEXTS[SHOP_HELP_CONFIRM]);
}
#pragma pop

/* tu file ShopConfirmConvoy */
#pragma push
PORT_C_END
#pragma cplusplus on

// the window of the picked item is wider while the shop asks
static inline void enlarge_item(V802A0384 *ITEM) {
  ITEM->RIGHT = ITEM->LEFT + 0x108;
  ITEM->MARGIN_X = 0x14;
  ITEM->MARGIN_Y = 0;
  ITEM->V8();
  ITEM->SHOW_FRAME = 1;
  ITEM->ARROW = 2;
}

#pragma force_active on
// the convoy was chosen: the units go, the item and the convoy stand below each other
extern "C" void ShopConfirmConvoy(BasesWeaponShopProc *OWNER) {
  BasesWeaponShopProc *PROC = OWNER;
  V8029C298 *BUYERS = (V8029C298 *)PROC->W.WINDOWS[SHOP_BUYERS];
  V802A0384 *ITEM = (V802A0384 *)WindowFind(BASES_LIST_OF(PROC), SHOP_ITEM_ID, 0);
  V802A0278 *CONVOY = (V802A0278 *)PROC->W.WINDOWS[SHOP_CONVOY];
  slide_out(PROC, BUYERS, Pos(OFF_SCREEN, BUYERS->TOP), 0);
  slide_in(PROC, ITEM, Pos(0x138, 0x74), 0);
  enlarge_item(ITEM);
  slide(PROC, CONVOY, Pos(CONVOY->LEFT, 0xA7), 0);
  CONVOY->MODE = 0;
  TalkContinueForScript(PROC->W.TEXTS[SHOP_ASK_WAREHOUSE]);
}
#pragma pop
PORT_C_BEGIN

/* tu file ShopTakeUnitAnswer */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma force_active on
// the answer for an item that goes to a unit
extern "C" void ShopTakeUnitAnswer(BasesWeaponShopProc *PROC) {
  s32 PRICE;
  V8029C298 *SUMMARY;
  ShopBuyerWindow *BUYERS;
  ItemSlot *ITEM;

  SUMMARY = WindowFind(BASES_LIST_OF(PROC), SHOP_SUMMARY_ID, 0);
  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES:
    BUYERS = (ShopBuyerWindow *)PROC->W.WINDOWS[SHOP_BUYERS];
    ITEM = PICKED_ITEM(PROC);
    PRICE = ItemGetWorth(ITEM);
    pay(PROC, PRICE);
    if (BUYERS->SELECTED != ROSTER_CONVOY) {
      Unit802BB9C4 *UNIT = RosterSelectedUnit(BUYERS);
      UnitAddItem(UNIT, item_id(ITEM));
    } else if (BMHasConvoy(&lbl_8033A708)) {
      ConvoyAddByIID(CONVOY_ITEMS, (char *)item_id(ITEM));
    }
    break;
  case PROMPT_NO:
    slide_out(PROC, SUMMARY, Pos(OFF_SCREEN, SUMMARY->TOP), 0);
    TalkContinueForScript(PROC->W.TEXTS[SHOP_ASK_WHOM]);
    ShopShowBuyers(PROC);
    const char *KEY = PROC->W.TEXTS[SHOP_HELP_BUYERS];
    set_shop_help(PROC, KEY);
    ProcGoto(PROC_OF(PROC), SHOP_AT_CHOOSE_BUYER);
    break;
  }
}
#pragma pop
PORT_C_BEGIN

/* tu file ShopAskUnit */
#pragma push
#pragma force_active on
// asks whether to buy it for the unit
void ShopAskUnit(BasesWeaponShopProc *PROC) {
  port_open_shop_prompt(PROC_OF(PROC), NULL, NULL);
  set_shop_help(PROC, PROC->W.TEXTS[SHOP_HELP_CONFIRM]);
}
#pragma pop

/* tu file ShopConfirmUnit */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma force_active on
// a unit was chosen: the units go, the item and the summary of the unit stand below each other
extern "C" void ShopConfirmUnit(BasesWeaponShopProc *PROC) {
  V8029BA44 *SUMMARY;
  V8029C298 *BUYERS = (V8029C298 *)PROC->W.WINDOWS[SHOP_BUYERS];
  V802A0384 *ITEM = (V802A0384 *)WindowFind(BASES_LIST_OF(PROC), SHOP_ITEM_ID, 0);

  slide_out(PROC, BUYERS, Pos(OFF_SCREEN, BUYERS->TOP), 0);
  slide_in(PROC, ITEM, Pos(0x138, 0x74), 0);
  enlarge_item(ITEM);
  SUMMARY = new V8029BA44(OFF_SCREEN, 0xA7, 0x108, 0x55, 0x190, SUMMARY_NAME | SUMMARY_LEVEL | SUMMARY_EXP | SUMMARY_HP | SUMMARY_MODEL, lbl_803791C0);
  SUMMARY->ID = SHOP_SUMMARY_ID;
  SUMMARY->MOVE_TICKS = 8;
  SUMMARY->DRAW_FLAGS |= 0x10;
#ifdef __MWERKS__
  UnitSummarySetUnit(SUMMARY, (u8 *)RosterSelectedUnit(static_cast<Ctor8016A5D8 *>(BUYERS)));
#else
  UnitSummarySetUnit(SUMMARY, RosterSelectedUnit(static_cast<Ctor8016A5D8 *>(BUYERS)));
#endif
  WindowAdd(BASES_LIST_OF(PROC), SUMMARY);
  slide_in(PROC, SUMMARY, Pos(0x138, SUMMARY->TOP), 0);
  TalkContinueForScript(PROC->W.TEXTS[SHOP_ASK_WHOM_CONFIRM]);
}
#pragma pop
PORT_C_BEGIN

/* tu file ShopChooseBuyer */
#pragma push
PORT_C_END
#pragma cplusplus on
#ifdef __MWERKS__
#include "game/pt_word.h"
// V9 of the roster with the point as Pt. the first function that gets a Pt back goes to the end of the object, here and in the
// original
struct RosterPoint {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual Pt cursor_position() const;
};
#endif
extern "C" {
u64 *ItemGetFlags(void *SLOT);
u8 UnitGetWeaponCount(void *UNIT);
u8 UnitGetItemCount(void *UNIT);
}

static inline Unit802BB9C4 *selected_buyer(Ctor8016A5D8 *BUYERS) { return RosterSelectedUnit(BUYERS); }

#pragma force_active on
// the choice of who gets the item. the bag follows the hand, on the convoy row the convoy's window takes its place. a buys, y
// opens
// the status screen, x the unit list, b goes back to the items
extern "C" {
void ShopChooseBuyer(BasesWeaponShopProc *PROC) {
  V802A0384 *ITEM;
  Unit802BB9C4 *UNIT;
  Ctor8016A5D8 *BUYERS;
  Unit802BB9C4 *NOW;
  void *SLOT;
  u32 PRESSED;
  u32 PRESSED_A;

  BUYERS = static_cast<Ctor8016A5D8 *>(PROC->W.WINDOWS[SHOP_BUYERS]);
  ITEM = static_cast<V802A0384 *>(WindowFind(BASES_LIST_OF(PROC), SHOP_ITEM_ID, 0));
  UNIT = selected_buyer(BUYERS);
  WindowsInput(BASES_LIST_OF(PROC));
  if (UNIT != RosterSelectedUnit(BUYERS)) {
    if (UNIT != 0 && RosterSelectedUnit(BUYERS) != 0) {
      NOW = RosterSelectedUnit(BUYERS);
      static_cast<Ctor80195C0C *>(PROC->W.WINDOWS[SHOP_BAG])->set_unit(NOW);
    } else if (UNIT != 0 && RosterSelectedUnit(BUYERS) == 0) {
      slide_out(PROC, static_cast<V8029C298 *>(PROC->W.WINDOWS[SHOP_BAG]), Pos(OFF_SCREEN, static_cast<V8029C298 *>(PROC->W.WINDOWS[SHOP_BAG])->TOP), 1);
      if (BMHasConvoy(&lbl_8033A708)) {
        WindowAdd(BASES_LIST_OF(PROC), (struct V80299D84 *)static_cast<V8029C298 *>(PROC->W.WINDOWS[SHOP_CONVOY]));
        slide_in(PROC, static_cast<V8029C298 *>(PROC->W.WINDOWS[SHOP_CONVOY]), Pos(0x134, static_cast<V8029C298 *>(PROC->W.WINDOWS[SHOP_CONVOY])->TOP), 0);
      }
      WindowRaise(BASES_LIST_OF(PROC), BUYERS);
    } else {
      WindowAdd(BASES_LIST_OF(PROC), (struct V80299D84 *)static_cast<V8029C298 *>(PROC->W.WINDOWS[SHOP_BAG]));
      slide_in(PROC, static_cast<V8029C298 *>(PROC->W.WINDOWS[SHOP_BAG]), Pos(0x138, static_cast<V8029C298 *>(PROC->W.WINDOWS[SHOP_BAG])->TOP), 1);
      static_cast<Ctor80195C0C *>(PROC->W.WINDOWS[SHOP_BAG])->set_unit(RosterSelectedUnit(BUYERS));
      if (BMHasConvoy(&lbl_8033A708)) {
        slide_out(PROC, static_cast<V8029C298 *>(PROC->W.WINDOWS[SHOP_CONVOY]), Pos(OFF_SCREEN, static_cast<V8029C298 *>(PROC->W.WINDOWS[SHOP_CONVOY])->TOP), 0);
      }
      WindowRaise(BASES_LIST_OF(PROC), BUYERS);
    }
    UNIT = RosterSelectedUnit(BUYERS);
  }
  ITEM->UNIT = UNIT;
  if (event_has_input()) {
    return;
  }
  PRESSED = pressed_buttons();
  PRESSED_A = PRESSED & PAD_KEY_A;
  if (PRESSED_A != 0 && UNIT != 0) {
    SLOT = ITEM->ITEM;
    SFXPlay(SFX_SELECT, 0x64);
    if ((*ItemGetFlags(SLOT) & (ITEM_WEAPON | ITEM_STAFF)) && UnitGetWeaponCount(UNIT) >= 4) {
      TalkContinueForScript(PROC->W.TEXTS[SHOP_ITEMMAX_NG]);
      set_shop_help(PROC, PROC->W.TEXTS[SHOP_HELP_REFUSED]);
      ProcGoto(PROC_OF(PROC), SHOP_AT_BAG_FULL);
      return;
    }
    if ((*ItemGetFlags(SLOT) & (ITEM_TOOL | ITEM_ACCESSORY)) && UnitGetItemCount(UNIT) >= 4) {
      TalkContinueForScript(PROC->W.TEXTS[SHOP_ITEMMAX_NG]);
      set_shop_help(PROC, PROC->W.TEXTS[SHOP_HELP_REFUSED]);
      ProcGoto(PROC_OF(PROC), SHOP_AT_BAG_FULL);
      return;
    }
    ProcGoto(PROC_OF(PROC), SHOP_AT_CONFIRM_UNIT);
    return;
  }
  if (PRESSED_A != 0 && UNIT == 0 && BUYERS->SELECTED == ROSTER_CONVOY) {
    if (!BMHasConvoy(&lbl_8033A708)) {
#ifdef __MWERKS__
      Pt POINT;
      POINT = ((RosterPoint *)BUYERS)->cursor_position();
      PopupHelpOpen(MH_NO_CONVOY, PROC, POINT.v[0], POINT.v[1]);
#else
      // RosterConvoyCursorPosition: the convoy row's cursor position
      const CtorSize POINT = BUYERS->client_position(CtorSize{BUYERS->MARGIN_X, (s16)(BUYERS->CLIENT_BOTTOM - BUYERS->CLIENT_TOP)});
      PopupHelpOpen(MH_NO_CONVOY, PROC, POINT.x, POINT.y);
#endif
      return;
    }
    SFXPlay(SFX_SELECT, 0x64);
    if (ConvoyFindFree(CONVOY_ITEMS) < 0) {
      TalkContinueForScript(PROC->W.TEXTS[SHOP_WHMAX_NG]);
      set_shop_help(PROC, PROC->W.TEXTS[SHOP_HELP_REFUSED]);
      ProcGoto(PROC_OF(PROC), SHOP_AT_CONVOY_FULL);
      return;
    }
    ProcGoto(PROC_OF(PROC), SHOP_AT_CONFIRM_CONVOY);
    return;
  }
  if ((PRESSED & PAD_KEY_Y) && UNIT != 0) {
    BasesOpenStatus(UNIT, PROC_OF(PROC), 0x01000000);
    PROC->W.RESUME_LABEL = SHOP_AT_CHOOSE_BUYER;
    ProcGoto(PROC_OF(PROC), SHOP_AT_STATUS_CLOSED);
    return;
  }
  if ((PRESSED & PAD_KEY_X) && UNIT != 0) {
    BasesOpenUnitList(UNIT, PROC_OF(PROC));
    PROC->W.RESUME_LABEL = SHOP_AT_CHOOSE_BUYER;
    ProcGoto(PROC_OF(PROC), SHOP_AT_UNIT_LIST_CLOSED);
    return;
  }
  if (PRESSED & PAD_KEY_B) {
    slide_out(PROC, BUYERS, Pos(OFF_SCREEN, BUYERS->TOP), 0);
    if (WindowFind(BASES_LIST_OF(PROC), SHOP_BAG_ID, 0) != NULL) {
      slide_out(PROC, static_cast<V8029C298 *>(PROC->W.WINDOWS[SHOP_BAG]), Pos(OFF_SCREEN, static_cast<V8029C298 *>(PROC->W.WINDOWS[SHOP_BAG])->TOP), 0);
    }
    release_shop_window(PROC->W.WINDOWS[SHOP_BAG]);
    if (WindowFind(BASES_LIST_OF(PROC), SHOP_CONVOY_ID, 0) != NULL) {
      slide_out(PROC, static_cast<V8029C298 *>(PROC->W.WINDOWS[SHOP_CONVOY]), Pos(OFF_SCREEN, static_cast<V8029C298 *>(PROC->W.WINDOWS[SHOP_CONVOY])->TOP), 0);
    }
    release_shop_window(PROC->W.WINDOWS[SHOP_CONVOY]);
    slide_out(PROC, ITEM, Pos(OFF_SCREEN, ITEM->TOP), 0);
    TalkContinueForScript(PROC->W.TEXTS[SHOP_ASK_OTHER_NO]);
    ShopShowItems(PROC);
    ProcGoto(PROC_OF(PROC), SHOP_AT_CHOOSE_ITEM);
    SFXPlay(SFX_CANCEL, 0x64);
  }
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ShopShowBuyers */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma force_active on
// shows the units with the bag of the one the hand is on, or with the convoy, and the picked item small above them
extern "C" void ShopShowBuyers(BasesWeaponShopProc *PROC) {
  V8029BAD0 *BUYERS;

  BUYERS = static_cast<V8029BAD0 *>(WindowFind(BASES_LIST_OF(PROC), SHOP_BUYERS_ID, 0));
  if (BUYERS == NULL) {
    BUYERS = static_cast<V8029BAD0 *>(PROC->W.WINDOWS[SHOP_BUYERS]);
    WindowAdd(BASES_LIST_OF(PROC), BUYERS);
  }
  BUYERS->SHOW_CURSOR = 1;
  if (BUYERS->LEFT != 0x118) {
    Pos POSITION(0x118, BUYERS->TOP);
    WindowSlideIn(PROC, BUYERS, &POSITION, 0);
  }
  if (BUYERS->SELECTED != ROSTER_CONVOY) {
    Ctor80195C0C *BAG = static_cast<Ctor80195C0C *>(WindowFind(BASES_LIST_OF(PROC), SHOP_BAG_ID, 0));
    if (BAG == NULL) {
      BAG = static_cast<Ctor80195C0C *>(PROC->W.WINDOWS[SHOP_BAG]);
      WindowAdd(BASES_LIST_OF(PROC), BAG);
    }
    BAG->set_unit(RosterSelectedUnit(BUYERS));
    if (BAG->LEFT != 0x138) {
      Pos POSITION(0x138, BAG->TOP);
      WindowSlideIn(PROC, BAG, &POSITION, 0);
    }
  } else if (BMHasConvoy(&lbl_8033A708)) {
    V802A0278 *CONVOY = static_cast<V802A0278 *>(WindowFind(BASES_LIST_OF(PROC), SHOP_CONVOY_ID, 0));
    if (CONVOY == NULL) {
      CONVOY = static_cast<V802A0278 *>(PROC->W.WINDOWS[SHOP_CONVOY]);
      WindowAdd(BASES_LIST_OF(PROC), CONVOY);
    }
    if (CONVOY->LEFT != 0x134) {
      Pos POSITION(0x134, CONVOY->TOP);
      WindowSlideIn(PROC, CONVOY, &POSITION, 0);
    }
  }
  V802A0384 *ITEM = static_cast<V802A0384 *>(WindowFind(BASES_LIST_OF(PROC), SHOP_ITEM_ID, 0));
  if (ITEM->SHOW_FRAME) {
    Pos POSITION(0x14C, 0x30);
    WindowSlide(PROC, ITEM, &POSITION, 0);
  }
  ITEM->RIGHT = ITEM->LEFT + 0xE8;
  ITEM->MARGIN_X = 8;
  ITEM->MARGIN_Y = 0;
  ITEM->V8();
  ITEM->SHOW_FRAME = 0;
  ITEM->ARROW = 0;
  WindowRaise(BASES_LIST_OF(PROC), BUYERS);
  set_shop_help(PROC, PROC->W.TEXTS[SHOP_HELP_BUYERS]);
}
#pragma pop
PORT_C_BEGIN

/* tu file ShopMakeBuyers */
#pragma push
PORT_C_END
#pragma cplusplus on

#include "game/bases/item_grid_classes.h"

extern "C" {
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
Ctor80195C0C *__ct__12Ctor80195C0CFlll();
void RosterAddUnit(Ctor8016A5D8 *BUYERS, Unit802BB9C4 *UNIT);

static inline void add_army(Ctor8016A5D8 *BUYERS, s32 ARMY) {
  for (Unit802BB9C4 *UNIT = (Unit802BB9C4 *)lbl_802D4744[ARMY].first; UNIT != NULL; UNIT = UNIT->NEXT) {
    RosterAddUnit(BUYERS, UNIT);
  }
}

// new Ctor80195C0C and new ShopItemWindow, with the constructors as this unit's own functions
#define NEW_BAG(BAG, CONSTRUCTOR) \
  { \
    BAG = (Ctor80195C0C *)__nw__FUl(sizeof(Ctor80195C0C)); \
    if (BAG) BAG = (*(Ctor80195C0C *(*)(void *, s32, s32, s32))&(*(Ctor80195C0C *(*)(void *, s32, s32, s32))&CONSTRUCTOR))(BAG, OFF_SCREEN, 0x108, 0x1F4); \
  }
#endif
}

static inline ItemSlot *selected_stock(void *GRID) {
#ifdef __MWERKS__
  return ItemListSelected((Ctor8017B60C *)GRID)->ITEM;
#else
  return static_cast<ShopItemGridWindow *>(GRID)->selection()->ITEM;
#endif
}

#pragma force_active on
// the question who gets the item: makes its window, the units of the army with a row for the convoy, the bag with the half it
// goes
// into, and the convoy
extern "C" void ShopMakeBuyers(BasesWeaponShopProc *PROC) {
  ItemSlot *PICKED = selected_stock(PROC->W.WINDOWS[SHOP_GRID]);
  V802A0384 *ITEM;
  V8029BAD0 *BUYERS;

  ITEM = new V802A0384(PROC->W.PICKED_X, PROC->W.PICKED_Y, 0xE8, 0, 0x32, lbl_803791C0);
  ITEM->ID = SHOP_ITEM_ID;
  ITEM->MOVE_TICKS = 8;
  ITEM->MARGIN_X = 8;
  ITEM->MARGIN_Y = 0;
  ITEM->V8();
  ITEM->ITEM = PICKED;
  ITEM->SHOW_FRAME = 0;
  ITEM->ARROW = 0;
  WindowAdd(BASES_LIST_OF(PROC), ITEM);
  Pos ITEM_POSITION(0x14C, 0x30);
  WindowSlide(PROC, ITEM, &ITEM_POSITION, 0);

  BUYERS = (V8029BAD0 *)PROC->W.WINDOWS[SHOP_BUYERS];
  if ((V8029BAD0 *)PROC->W.WINDOWS[SHOP_BUYERS] == NULL) {
#ifdef __MWERKS__
    PROC->W.WINDOWS[SHOP_BUYERS] = new V8029BAD0(Pos(OFF_SCREEN, 0x6C), Pos(0x128, 0x9A), 0x1F4);
#else
    PROC->W.WINDOWS[SHOP_BUYERS] = new V8029BAD0(CtorSize{OFF_SCREEN, 0x6C}, CtorSize{0x128, 0x9A}, 0x1F4);
#endif
    if ((V8029BAD0 *)PROC->W.WINDOWS[SHOP_BUYERS]) {
      ((V8029BAD0 *)PROC->W.WINDOWS[SHOP_BUYERS])->REFERENCES++;
    }
    BUYERS = (V8029BAD0 *)PROC->W.WINDOWS[SHOP_BUYERS];
#ifndef __MWERKS__
    if (BUYERS == NULL) return;
#endif
    BUYERS->ID = SHOP_BUYERS_ID;
    BUYERS->MOVE_TICKS = 8;
    BUYERS->ROW_HEIGHT = 0x1A;
    BUYERS->MARGIN_Y = 2;
#ifdef __MWERKS__
    BUYERS->set_visible_rows(4);
#else
    BUYERS->SHOWN_ROWS = 4;
#endif
    BUYERS->COLUMNS = 2;
#ifdef __MWERKS__
    add_army(BUYERS, FACTION_PLAYER);
    add_army(BUYERS, FACTION_ABSENT);
#else
    BUYERS->append_group(FACTION_PLAYER);
    BUYERS->append_group(FACTION_ABSENT);
#endif
    if (lbl_802F99A8.UNIT) {
      RosterSelectUnit(BUYERS, lbl_802F99A8.UNIT);
    }
  }
  BUYERS->SHOW_CURSOR = 0;
  WindowAdd(BASES_LIST_OF(PROC), BUYERS);
  if (BUYERS->LEFT != 0x118) {
    slide_in(PROC, BUYERS, Pos(0x118, BUYERS->TOP), 0);
  }

  if (*ItemGetFlags(PICKED) & (ITEM_WEAPON | ITEM_STAFF)) {
    Ctor80195C0C *BAG;
#ifdef __MWERKS__
    NEW_BAG(BAG, __ct__12Ctor80195C0CFlll)
#else
    BAG = new Ctor80195C0C(OFF_SCREEN, 0x108, 0x1F4);
#endif
    PROC->W.WINDOWS[SHOP_BAG] = BAG;
  } else {
    Ctor80195C0C *BAG;
#ifdef __MWERKS__
    NEW_BAG(BAG, BagShopItemsNew)
#else
    BAG = new ShopItemWindow(OFF_SCREEN, 0x108, 0x1F4);
#endif
    PROC->W.WINDOWS[SHOP_BAG] = BAG;
  }
  if ((Ctor80195C0C *)PROC->W.WINDOWS[SHOP_BAG]) {
    ((Ctor80195C0C *)PROC->W.WINDOWS[SHOP_BAG])->REFERENCES++;
  }
#ifndef __MWERKS__
  if (PROC->W.WINDOWS[SHOP_BAG] == NULL) return;
#endif
  ((Ctor80195C0C *)PROC->W.WINDOWS[SHOP_BAG])->ID = SHOP_BAG_ID;
  ((Ctor80195C0C *)PROC->W.WINDOWS[SHOP_BAG])->MOVE_TICKS = 8;
  ((Ctor80195C0C *)PROC->W.WINDOWS[SHOP_BAG])->SHOW_CURSOR = 0;

  PROC->W.WINDOWS[SHOP_CONVOY] = new V802A0278(OFF_SCREEN, 0x108, 0x110, 0x80, 0x1F4, lbl_803791C0);
  if ((V802A0278 *)PROC->W.WINDOWS[SHOP_CONVOY]) {
    ((V802A0278 *)PROC->W.WINDOWS[SHOP_CONVOY])->REFERENCES++;
  }
  ((V802A0278 *)PROC->W.WINDOWS[SHOP_CONVOY])->ID = SHOP_CONVOY_ID;
  ((V802A0278 *)PROC->W.WINDOWS[SHOP_CONVOY])->MOVE_TICKS = 8;
  static_cast<V802A0278 *>(PROC->W.WINDOWS[SHOP_CONVOY])->SELECTED = PICKED->ITEM;
  ((V802A0278 *)PROC->W.WINDOWS[SHOP_CONVOY])->MODE = 1;
  WindowRaise(BASES_LIST_OF(PROC), BUYERS);
  if (BUYERS->SELECTED != ROSTER_CONVOY) {
    WindowAdd(BASES_LIST_OF(PROC), (Ctor80195C0C *)PROC->W.WINDOWS[SHOP_BAG]);
    ((Ctor80195C0C *)PROC->W.WINDOWS[SHOP_BAG])->set_unit(RosterSelectedUnit(BUYERS));
    if (((Ctor80195C0C *)PROC->W.WINDOWS[SHOP_BAG])->LEFT != 0x138) {
      slide_in(PROC, (Ctor80195C0C *)PROC->W.WINDOWS[SHOP_BAG], Pos(0x138, ((Ctor80195C0C *)PROC->W.WINDOWS[SHOP_BAG])->TOP), 0);
    }
  } else if (BMHasConvoy(&lbl_8033A708)) {
    WindowAdd(BASES_LIST_OF(PROC), (V802A0278 *)PROC->W.WINDOWS[SHOP_CONVOY]);
    if (((V802A0278 *)PROC->W.WINDOWS[SHOP_CONVOY])->LEFT != 0x134) {
      slide_in(PROC, (V802A0278 *)PROC->W.WINDOWS[SHOP_CONVOY], Pos(0x134, ((V802A0278 *)PROC->W.WINDOWS[SHOP_CONVOY])->TOP), 0);
    }
  }
  TalkContinueForScript(PROC->W.TEXTS[SHOP_ASK_WHOM]);
  set_shop_help(PROC, PROC->W.TEXTS[SHOP_HELP_BUYERS]);
}
#pragma pop
PORT_C_BEGIN

/* tu file ShopHideItems */
#pragma push
#include "game/bases/window_point_pair.h"

#ifdef __MWERKS__
#include "game/bases/item_grid_record.h"
#endif

#pragma force_active on
// keeps where the picked item stands, its window starts there, and slides the list out
void ShopHideItems(BasesWeaponShopProc *PROC) {
  ShopPositionWindow *WINDOW = (ShopPositionWindow *)PROC->W.WINDOWS[SHOP_GRID];
#ifdef __MWERKS__
  const Win8017B60C *GRID = (const Win8017B60C *)WINDOW;
  WindowToScreen((const Rec8014071C *)WINDOW, (Pt8014071C *)&PROC->W.PICKED_X, &GRID->CURSOR);
#else
  ShopItemGridWindow *GRID = static_cast<ShopItemGridWindow *>(WINDOW);
  const CtorSize CURSOR = GRID->client_position(CtorSize{GRID->CURSOR_X, GRID->CURSOR_Y});
  PROC->W.PICKED_X = CURSOR.x;
  PROC->W.PICKED_Y = CURSOR.y;
#endif
  {
    s16 TOP = WINDOW->TOP;
    Pair8014071C POSITION;
    POSITION.a = OFF_SCREEN;
    POSITION.b = TOP;
    WindowSlideOut(PROC, WINDOW, &POSITION, 0);
  }
  WINDOW = (ShopPositionWindow *)WindowFind(BASES_LIST_OF(PROC), SHOP_PRICE_ID, 0);
#ifndef __MWERKS__
  // gone already when b came back to the items while it slid out, see ShopShowItems
  if (WINDOW == NULL) return;
#endif
  {
    s16 TOP = WINDOW->TOP;
    Pair8014071C POSITION;
    POSITION.a = OFF_SCREEN;
    POSITION.b = TOP;
    WindowSlideOut(PROC, WINDOW, &POSITION, 0);
  }
}
#pragma pop

/* tu file ShopTakeItemAnswer */
#pragma push
#pragma force_active on
// the answer to "buy or not"
void ShopTakeItemAnswer(BasesWeaponShopProc *PROC) {
  switch (lbl_802F99A8.MODE) {
  case PROMPT_NO:
    TalkContinueForScript(PROC->W.TEXTS[SHOP_ASK_OTHER_NO]);
    set_shop_help(PROC, PROC->W.TEXTS[SHOP_HELP_ITEMS]);
    ProcGoto(PROC_OF(PROC), SHOP_AT_CHOOSE_ITEM);
    break;
  case PROMPT_YES:
    break;
  }
}
#pragma pop

/* tu file ShopAskItem */
#pragma push
#pragma force_active on
// asks whether to buy the item
void ShopAskItem(BasesWeaponShopProc *PROC) {
  port_open_shop_prompt(PROC_OF(PROC), MMM_BUY, MMM_DENIAL);
  set_shop_help(PROC, PROC->W.TEXTS[SHOP_HELP_CONFIRM]);
}
#pragma pop

/* tu file ShopChooseItem */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma pool_strings on
#pragma use_lmw_stmw on

#ifdef __MWERKS__
// the item grid, as far as it is used here
struct StockGrid {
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
  virtual Pt cursor_position();
  u8 PAD[0x4C - 4];
  u8 SHOW_CURSOR;
};
typedef ItemGridSelection StockEntry;
#define SELECTED_ENTRY(GRID) ItemListSelected((Ctor8017B60C *)(GRID))
#define CURSOR_AT(AT, GRID) Pt AT; AT = (GRID)->cursor_position()
#define AT_X(AT) (f32)AT.v[0]
#define AT_Y(AT) (f32)AT.v[1]
#else
typedef ShopItemGridWindow StockGrid;
typedef ItemGridEntry StockEntry;
#define SELECTED_ENTRY(GRID) (GRID)->selection()
#define CURSOR_AT(AT, GRID) const CtorSize AT = (GRID)->selection_position()
#define AT_X(AT) AT.x
#define AT_Y(AT) AT.y
#endif

static inline bool event_has_input_now(void) {
  return (lbl_803753B0 & EVENT_SUSPENDED) && !(lbl_803753B0 & EVENT_PLAYER_PAD);
}

#pragma force_active on
// the choice of an item. a asks whether to buy it, y opens the help on it, b leaves the shop
extern "C" void ShopChooseItem(BasesWeaponShopProc *PROC) {
  StockGrid *GRID;
  StockEntry *ENTRY;
  V802A031C *PRICE_WINDOW;
  u32 PRESSED;
  ItemSlot *ITEM;
  s32 PRICE;

  GRID = (StockGrid *)PROC->W.WINDOWS[SHOP_GRID];
  ENTRY = SELECTED_ENTRY(GRID);
  GRID->SHOW_CURSOR = 1;
  WindowsInput(BASES_LIST_OF(PROC));
  if (ENTRY != SELECTED_ENTRY(GRID)) {
    ENTRY = SELECTED_ENTRY(GRID);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      if (ENTRY != NULL) {
        CURSOR_AT(AT, GRID);
        HelpGoToItem(&lbl_8033AD68, ENTRY->ITEM, AT_X(AT), AT_Y(AT));
      } else {
        HelpClose(&lbl_8033AD68);
      }
    }
  }
#ifndef __MWERKS__
  // after a quick b both can be gone, see ShopShowItems. a console stops with an exception then, here they come back
  if (WindowFind(BASES_LIST_OF(PROC), SHOP_GRID_ID, 0) == NULL || WindowFind(BASES_LIST_OF(PROC), SHOP_PRICE_ID, 0) == NULL) {
    ShopShowItems(PROC);
  }
#endif
  PRICE_WINDOW = (V802A031C *)WindowFind(BASES_LIST_OF(PROC), SHOP_PRICE_ID, 0);
#ifdef __MWERKS__
  PRICE_WINDOW->SELECTED = ENTRY->ITEM->ITEM;
#else
  PRICE_WINDOW->SELECTED = ENTRY != NULL ? ENTRY->ITEM->ITEM : NULL;
#endif
  if (event_has_input_now()) {
    return;
  }
  PRESSED = pressed_buttons();
  if ((PRESSED & PAD_KEY_A) && ENTRY != NULL && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    ITEM = ENTRY->ITEM;
    PRICE = ItemGetWorth(ITEM);
    if ((s32)(PROC->W.PRICE_FACTOR * PRICE) > lbl_8033A708.GOLD) {
      SFXPlay(SFX_MISS, 0x64);
      TalkContinueForScript(PROC->W.TEXTS[SHOP_NOMONEY_NG]);
      const char *KEY = PROC->W.TEXTS[SHOP_HELP_REFUSED];
      set_shop_help(PROC, KEY);
      ProcGoto(PROC_OF(PROC), SHOP_AT_NO_MONEY);
    } else {
      SFXPlay(SFX_SELECT, 0x64);
      PRICE = ItemGetWorth(ITEM);
      MessageSetVariableNumber(0, PROC->W.PRICE_FACTOR * PRICE);
      TalkContinueForScript(PROC->W.TEXTS[SHOP_ASK_CONFIRM]);
      ProcWake(PROC_OF(PROC));
    }
  } else if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68) && ENTRY != NULL) {
    CURSOR_AT(AT, GRID);
    HelpOpenItem(&lbl_8033AD68, PROC_OF(PROC), ENTRY->ITEM, AT_X(AT), AT_Y(AT));
    lbl_8033AD68.FLAGS |= lbl_803770D4;
  } else if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
    HelpClose(&lbl_8033AD68);
  } else if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    GRID->SHOW_CURSOR = 0;
    slide_out(PROC, PRICE_WINDOW, Pos(OFF_SCREEN, PRICE_WINDOW->TOP), 0);
    ProcGoto(PROC_OF(PROC), SHOP_AT_LEAVE);
    SFXPlay(SFX_CANCEL, 0x64);
  }
}
#pragma pop
PORT_C_BEGIN

/* tu file ShopShowItems */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma force_active on
// shows what the shop has, with the window for the price and the gold. both are still found while they slide out, so a quick b in
// the choice of the buyer makes no new ones and the end of the slide takes them away
extern "C" void ShopShowItems(BasesWeaponShopProc *PROC) {
  V802A031C *PRICE_WINDOW;
  V8029C298 *GRID;

  GRID = WindowFind(BASES_LIST_OF(PROC), SHOP_GRID_ID, 0);
  if (GRID == NULL) {
    GRID = (V8029C298 *)PROC->W.WINDOWS[SHOP_GRID];
    WindowAdd(BASES_LIST_OF(PROC), GRID);
  }
  if (GRID->LEFT != 0x108) {
    Pos POSITION(0x108, GRID->TOP);
    WindowSlideIn(PROC, GRID, &POSITION, 0);
  }
  if (WindowFind(BASES_LIST_OF(PROC), SHOP_PRICE_ID, 0) == NULL) {
    PRICE_WINDOW = new V802A031C(OFF_SCREEN, 0x148, 0xE9, 0x47, 0x1F4, lbl_803791C0);
    PRICE_WINDOW->ID = SHOP_PRICE_ID;
    PRICE_WINDOW->MOVE_TICKS = 8;
    PRICE_WINDOW->SELECTED = selected_stock(GRID)->ITEM;
    WindowAdd(BASES_LIST_OF(PROC), PRICE_WINDOW);
    Pos POSITION(0x158, PRICE_WINDOW->TOP);
    WindowSlideIn(PROC, PRICE_WINDOW, &POSITION, 0);
  }
  WindowRaise(BASES_LIST_OF(PROC), GRID);
  set_shop_help(PROC, PROC->W.TEXTS[SHOP_HELP_ITEMS]);
}
#pragma pop
PORT_C_BEGIN

/* tu file ShopWelcome */
#pragma push
#ifdef __MWERKS__
void ItemListAdd(void *GRID, void *ITEM, sptr UNIT);
void ItemListSort(ShopItemGridNative *GRID);
void *ShopGridNew(void *STORAGE, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT);
#endif

#pragma force_active on
// the shopkeeper's welcome, and the list with everything the shop has
void ShopWelcome(BasesWeaponShopProc *PROC) {
#ifdef __MWERKS__
  LinkData *NODE;
  LinkData *END;
  ShopItemGridNative *GRID;
  void *NEW_GRID;

  NEW_GRID = (*(void *(*)(u32 SIZE))&(*(void *(*)(u32 SIZE))&__nw__FUl))(sizeof(ShopItemGridNative));
  if (NEW_GRID != NULL) {
    NEW_GRID = (*(void *(*)(void *STORAGE, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER))&(*(void *(*)(void *STORAGE, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER))&ShopGridNew))(NEW_GRID, 0x108, 0x6C, 0x138, 0xD8, 0x1F4);
  }
  PROC->W.WINDOWS[SHOP_GRID] = NEW_GRID;
  if (PROC->W.WINDOWS[SHOP_GRID] != NULL) {
    ((ShopItemGridNative *)PROC->W.WINDOWS[SHOP_GRID])->BASE.BASE.BASE.REFERENCES++;
  }
  GRID = (ShopItemGridNative *)PROC->W.WINDOWS[SHOP_GRID];
  GRID->BASE.BASE.BASE.ID = SHOP_GRID_ID;
  GRID->BASE.BASE.BASE.MOVE_TICKS = 8;
  GRID->BASE.ITEMS_Y = 2;
  GRID->SCALE = PROC->W.PRICE_FACTOR;
  END = (LinkData *)&PROC->W.ITEMS.END;
  for (NODE = (LinkData *)PROC->W.ITEMS.END.NEXT; NODE != END; NODE = NODE->NEXT) {
    ItemListAdd(GRID, NODE->DATA, 0);
  }
  ItemListSort(GRID);
  GRID->BASE.SHOW_CURSOR = 0;
  WindowAdd(BASES_LIST_OF(PROC), (struct V80299D84 *)GRID);
#else
  ShopItemGridWindow *GRID = new ShopItemGridWindow(0x108, 0x6C, 0x138, 0xD8, 0x1F4);
  PROC->W.WINDOWS[SHOP_GRID] = GRID;
  if (GRID == NULL) return;
  GRID->REFERENCES++;
  GRID->ID = SHOP_GRID_ID;
  GRID->MOVE_TICKS = 8;
  GRID->ITEMS_Y = 2;
  GRID->SCALE = PROC->W.PRICE_FACTOR;
  Link *END = &PROC->W.ITEMS.END;
  for (Link *NODE = END->NEXT; NODE != END; NODE = NODE->NEXT) {
    GRID->append(&reinterpret_cast<WeaponItemNode *>(NODE)->val.SLOT, NULL);
  }
  GRID->sort();
  GRID->SHOW_CURSOR = 0;
  WindowAdd(BASES_LIST_OF(PROC), GRID);
#endif
  TalkOpen(PROC->W.TEXTS[SHOP_WELCOME], PROC_OF(PROC));
  set_shop_help(PROC, PROC->W.TEXTS[SHOP_HELP_WELCOME]);
}
#pragma pop

/* tu file ShopInit */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma opt_common_subs off

#define HELP_LINE_ONE lbl_803791C0
#include "game/bases/help_line.h"

extern "C" {
void *ItemGetByIID(const char *IID);
s8 UnitFindItemSlot(Unit802BB9C4 *UNIT, void *ITEM);
#ifdef PORT_GAME_SDK
s32 strlen(const char *);
#endif

static inline Unit802BB9C4 *unit_at(u8 INDEX) {
  if (INDEX != 0) {
    return &lbl_802BB9C4[INDEX - 1];
  }
  return 0;
}
}

#pragma force_active on
// the start of a shop: the help line, and half the price when somebody or the convoy has the silver card
extern "C" void ShopInit(BasesWeaponShopProc *PROC) {
  s32 i;
  ItemRec *CARD;
  u8 INDEX;
  u8 HAS_CARD;
  V8029DD78 *LINE;
  Unit802BB9C4 *UNIT;
  u8 ARMIES[8];

#ifdef __MWERKS__
  LINE = (V8029DD78 *)(*(void *(*)(s32 SIZE))&(*(void *(*)(s32 SIZE))&__nw__FUl))(sizeof(V8029DD78));
  if (LINE) {
    init_help_line(LINE, 0x5A);
  }
  LINE->ID = HELP_LINE_ID;
  LINE->ALIGN = LABEL_CENTER;
  // an empty text
  StrAssignChars(&LINE->LABEL, (sptr)(lbl_802839D0 + 0x50F), strlen(lbl_802839D0 + 0x50F));
  LINE->DRAW_FLAGS |= 0x10;
  LINE->STYLE = 1;
#else
  LINE = new BasesHelpWindow(0x5A, lbl_803791C0);
#endif
  WindowAdd(BASES_LIST_OF(PROC), LINE);
  const char *KEY = PROC->W.TEXTS[SHOP_HELP_WELCOME];
  set_shop_help(PROC, KEY);
  HAS_CARD = 0;
  PROC->W.PRICE_FACTOR = lbl_803791C0;
  CARD = (ItemRec *)ItemGetByIID(IID_SILVERCARD);
  FactionMaskForQuery(4, ARMIES);
  for (i = 1; i <= 0x9F; i++) {
    INDEX = i;
    UNIT = unit_at(INDEX);
    if (UNIT->KEY != 0 && ARMIES[UNIT->GROUP->FACTION] != 0 && UnitFindItemSlot(UNIT, CARD) >= 0) {
      HAS_CARD = 1;
      break;
    }
  }
  if (!HAS_CARD && ConvoyFind(CONVOY_ITEMS, CARD) >= 0) {
    HAS_CARD = 1;
  }
  if (HAS_CARD) {
    PROC->W.PRICE_FACTOR *= (0.5f);
  }
}
#pragma pop
PORT_C_BEGIN

/* tu file BagShopItemsNew */
#pragma push
PORT_C_END
#pragma cplusplus on

#include "game/bases/bag_shop_items_view.h"

#pragma force_active on
#ifdef __MWERKS__
// the constructor of ShopItemWindow: the bag of the shops with the half for items
extern "C" Rec80195BB4 *BagShopItemsNew(Rec80195BB4 *BAG) {
  (*(void (*)(void *))&(*(void (*)(void *))&__ct__12Ctor80195C0CFlll))(BAG);
  BAG->VT = (*(u8 (*)[])&(*(u8 (*)[])&lbl_802A0694));
  BAG->X60 = BAG_ITEMS;
  ((VSlots9 *)BAG)->v8();
  return BAG;
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file __ct__12Ctor80195C0CFlll */
#pragma push
PORT_C_END
#pragma cplusplus on

#ifndef __MWERKS__
Ctor80195C0C::~Ctor80195C0C() = default;

void Ctor80195C0C::V8() {
  CLIENT_LEFT = 2;
  CLIENT_TOP = 2;
  CLIENT_RIGHT = 0x106;
  CLIENT_BOTTOM = 0x86;
}
#endif

// the bag of the shops with the half for weapons and staves
Ctor80195C0C::Ctor80195C0C(s32 X, s32 Y, s32 LAYER) : V8029DCD8(X, Y, 0x108, 0x88, LAYER, lbl_803791C0) {
  MARGIN_X = 0x18;
  MARGIN_Y = 0xA;
  ROW_HEIGHT = 0x1C;
  HALVES = BAG_WEAPONS;
  V8();
}
#ifndef __MWERKS__
ShopItemWindow::ShopItemWindow(s32 X, s32 Y, s32 LAYER) : Ctor80195C0C(X, Y, LAYER) {
  HALVES = BAG_ITEMS;
  V8();
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file BagShopItemsDestroy */
#pragma push
#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

#pragma force_active on
// destroys the bag with the half for items
void *BagShopItemsDestroy(u8 *OBJECT, s16 DELETES) {
#ifdef __MWERKS__
  if (OBJECT) {
    *(void **)OBJECT = (*(u8 (*)[])&(*(u8 (*)[])&lbl_802A0694));
    if (OBJECT) {
      *(void **)OBJECT = (*(u8 (*)[])&(*(u8 (*)[])&__vt__12Ctor80195C0C));
      BagDestroy(OBJECT, 0);
    }
    if (DELETES > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
#else
  if (OBJECT != NULL) {
    ShopItemWindow *WINDOW = reinterpret_cast<ShopItemWindow *>(OBJECT);
    if (DELETES > 0) delete WINDOW;
    else WINDOW->~ShopItemWindow();
  }
  return OBJECT;
#endif
}
#pragma pop

/* tu file __ct__9V8029BAD0FRC3PosRC3Posl */
#pragma push
PORT_C_END
#pragma cplusplus on

extern "C" {
#ifdef __MWERKS__
void __ct__12Ctor8016A5D8FRC3PosRC3Poslll(void *WINDOW, const Pos &POSITION, const Pos &SIZE, s32 LAYER);
#endif
}

// the constructor of the roster with the row for the convoy

#ifdef __MWERKS__
extern "C" V8029BAD0 *__ct__9V8029BAD0FRC3PosRC3Posl(V8029BAD0 *WINDOW, const Pos &POSITION,
    const Pos &SIZE, s32 LAYER) {
  __ct__12Ctor8016A5D8FRC3PosRC3Poslll(WINDOW, POSITION, SIZE, LAYER);
  reinterpret_cast<Win8029C298 *>(WINDOW)->VT = STATIC_VTABLE(lbl_8029BAD0);
  WINDOW->SHOWN_ROWS = 1;
  WINDOW->V8();
  return WINDOW;
}
#else
V8029BAD0::V8029BAD0(const CtorSize &POSITION, const CtorSize &SIZE, s32 LAYER)
  : Ctor8016A5D8(POSITION, SIZE, LAYER), SHOWN_ROWS(1) {
  V8();
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file ShopGridNew */
#pragma push
#ifdef __MWERKS__
#include "game/bases/item_grid_classes.h"
typedef struct ShopScrollNative {
  Win8029C298 BASE;
  s16 TOTAL, VISIBLE, SCROLL;
  s32 ORIENTATION, STYLE;
} ShopScrollNative;

PORT_LAYOUT(ShopItemGridNativeScrollStyle, PORT_OFFSET(ShopScrollNative, STYLE) == 0x48)

void __ct__12Ctor8017B60CFlllll(void *WINDOW, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT);

#pragma push
#pragma force_active on
#pragma push
// the constructor of the list of a shop, which has the price beside each item
void *ShopGridNew(void *STORAGE, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT) {
  ShopItemGridNative *GRID = (ShopItemGridNative *)STORAGE;
  __ct__12Ctor8017B60CFlllll(STORAGE, X, Y, WIDTH, HEIGHT);
  GRID->BASE.BASE.BASE.VT = lbl_8029C3C0;
  GRID->SCALE = lbl_803791C0;
  GRID->BASE.ITEMS_X = 0xC;
  GRID->BASE.ITEMS_Y = 0;
  GRID->BASE.VISIBLE_ROWS = (HEIGHT - (GRID->BASE.ITEMS_Y + 0xC)) / 32;
  ((ShopScrollNative *)GRID->BASE.F48)->STYLE = 2;
  return STORAGE;
}

#else
PORT_C_END

ShopItemGridWindow::ShopItemGridWindow(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER)
  : Ctor8017B60C(X, Y, WIDTH, HEIGHT, LAYER), SCALE(lbl_803791C0) {
  ITEMS_X = 0xC;
  VISIBLE_ROWS = (HEIGHT - 0xC) / 32;
  if (SCROLLBAR != NULL) SCROLLBAR->STYLE = 2;
}

PORT_C_BEGIN
#endif
#pragma pop
#pragma pop
#pragma pop

#pragma push
PORT_C_END
#pragma cplusplus on
#pragma force_active on
extern "C" {
PORT_SECTION(".rodata") char lbl_802839D0[0x570] =
  "\055\000\103\000\102\000\101\000\202\310\202\265\000\203\166\203\214\203\103\203\204\201\133\000\202\142\202\157\000\102\141\163"
  "\145\163\127\145\141\160\157\156\111\164\145\155\123\150\157\160\120\162\157\143\000\111\111\104\137\111\122\117\116\123\127\117"
  "\122\104\000\111\111\104\137\111\122\117\116\114\101\116\103\105\000\111\111\104\137\111\122\117\116\101\130\105\000\111\111\104"
  "\137\111\122\117\116\102\117\127\000\111\111\104\137\106\111\122\105\000\111\111\104\137\127\111\116\104\000\111\111\104\137\124"
  "\110\125\116\104\105\122\000\111\111\104\137\114\111\107\110\124\116\111\116\107\000\111\111\104\137\114\111\126\105\000\111\111"
  "\104\137\126\125\114\116\105\122\101\122\131\000\115\105\123\123\137\127\123\110\117\120\137\116\101\115\105\000\115\105\123\123"
  "\137\127\123\110\117\120\137\127\105\114\103\117\115\105\000\115\105\123\123\137\127\123\110\117\120\137\101\123\113\137\117\124"
  "\110\105\122\137\131\105\123\000\115\105\123\123\137\127\123\110\117\120\137\101\123\113\137\117\124\110\105\122\137\116\117\000"
  "\115\105\123\123\137\127\123\110\117\120\137\101\123\113\137\103\117\116\106\111\122\115\000\115\105\123\123\137\127\123\110\117"
  "\120\137\101\123\113\137\127\110\117\115\000\115\105\123\123\137\127\123\110\117\120\137\101\123\113\137\127\110\117\115\137\103"
  "\117\116\106\111\122\115\000\115\105\123\123\137\127\123\110\117\120\137\101\123\113\137\127\101\122\105\110\117\125\123\105\000"
  "\115\105\123\123\137\127\123\110\117\120\137\116\117\115\117\116\105\131\137\116\107\000\115\105\123\123\137\127\123\110\117\120"
  "\137\116\117\115\117\116\105\131\137\116\107\137\116\105\130\124\000\115\105\123\123\137\127\123\110\117\120\137\111\124\105\115"
  "\115\101\130\137\116\107\000\115\105\123\123\137\127\123\110\117\120\137\111\124\105\115\115\101\130\137\116\107\137\116\105\130"
  "\124\000\115\105\123\123\137\127\123\110\117\120\137\101\116\111\115\101\114\137\116\107\000\115\105\123\123\137\127\123\110\117"
  "\120\137\101\116\111\115\101\114\137\116\107\137\116\105\130\124\000\115\105\123\123\137\127\123\110\117\120\137\127\110\115\101"
  "\130\137\116\107\000\115\105\123\123\137\127\123\110\117\120\137\127\110\115\101\130\137\116\107\137\116\105\130\124\000\115\105"
  "\123\123\137\127\123\110\117\120\137\124\110\101\116\113\123\000\115\105\123\123\137\127\123\110\117\120\137\110\105\114\120\060"
  "\060\000\115\105\123\123\137\127\123\110\117\120\137\110\105\114\120\060\061\000\115\105\123\123\137\127\123\110\117\120\137\110"
  "\105\114\120\060\062\000\115\105\123\123\137\127\123\110\117\120\137\110\105\114\120\060\063\000\115\105\123\123\137\127\123\110"
  "\117\120\137\110\105\114\120\060\064\000\115\105\123\123\137\127\123\110\117\120\137\110\105\114\120\060\065\000\115\105\123\123"
  "\137\127\123\110\117\120\137\105\130\111\124\000\115\105\123\123\137\111\123\110\117\120\137\116\101\115\105\000\115\105\123\123"
  "\137\111\123\110\117\120\137\127\105\114\103\117\115\105\000\115\105\123\123\137\111\123\110\117\120\137\101\123\113\137\117\124"
  "\110\105\122\137\131\105\123\000\115\105\123\123\137\111\123\110\117\120\137\101\123\113\137\117\124\110\105\122\137\116\117\000"
  "\115\105\123\123\137\111\123\110\117\120\137\101\123\113\137\103\117\116\106\111\122\115\000\115\105\123\123\137\111\123\110\117"
  "\120\137\101\123\113\137\127\110\117\115\000\115\105\123\123\137\111\123\110\117\120\137\101\123\113\137\127\110\117\115\137\103"
  "\117\116\106\111\122\115\000\115\105\123\123\137\111\123\110\117\120\137\101\123\113\137\127\101\122\105\110\117\125\123\105\000"
  "\115\105\123\123\137\111\123\110\117\120\137\116\117\115\117\116\105\131\137\116\107\000\115\105\123\123\137\111\123\110\117\120"
  "\137\116\117\115\117\116\105\131\137\116\107\137\116\105\130\124\000\115\105\123\123\137\111\123\110\117\120\137\111\124\105\115"
  "\115\101\130\137\116\107\000\115\105\123\123\137\111\123\110\117\120\137\111\124\105\115\115\101\130\137\116\107\137\116\105\130"
  "\124\000\115\105\123\123\137\111\123\110\117\120\137\101\116\111\115\101\114\137\116\107\000\115\105\123\123\137\111\123\110\117"
  "\120\137\101\116\111\115\101\114\137\116\107\137\116\105\130\124\000\115\105\123\123\137\111\123\110\117\120\137\127\110\115\101"
  "\130\137\116\107\000\115\105\123\123\137\111\123\110\117\120\137\127\110\115\101\130\137\116\107\137\116\105\130\124\000\115\105"
  "\123\123\137\111\123\110\117\120\137\124\110\101\116\113\123\000\115\105\123\123\137\111\123\110\117\120\137\110\105\114\120\060"
  "\060\000\115\105\123\123\137\111\123\110\117\120\137\110\105\114\120\060\061\000\115\105\123\123\137\111\123\110\117\120\137\110"
  "\105\114\120\060\062\000\115\105\123\123\137\111\123\110\117\120\137\110\105\114\120\060\063\000\115\105\123\123\137\111\123\110"
  "\117\120\137\110\105\114\120\060\064\000\115\105\123\123\137\111\123\110\117\120\137\110\105\114\120\060\065\000\115\105\123\123"
  "\137\111\123\110\117\120\137\105\130\111\124\000\123\106\130\137\123\131\123\137\115\123\107\137\117\113\061\000\123\106\130\137"
  "\123\131\123\137\123\105\114\105\103\124\061\000\115\110\137\111\127\101\122\105\110\117\125\123\105\137\106\060\060\000\123\106"
  "\130\137\123\131\123\137\103\101\116\103\105\114\061\000\115\115\115\137\102\125\131\000\115\115\115\137\104\105\116\111\101\114"
  "\000\123\106\130\137\123\131\123\137\115\111\123\123\061\000\000\111\111\104\137\123\111\114\126\105\122\103\101\122\104\000\115"
  "\145\155\157\162\171\040\141\154\154\157\143\141\164\151\157\156\040\146\141\151\154\165\162\145\000\142\141\163\151\143\137\163"
  "\164\162\151\156\147\072\072\154\145\156\147\164\150\040\145\162\162\157\162\056\040\040\122\145\163\151\172\151\156\147\040\157"
  "\165\164\040\157\146\040\162\141\156\147\145\012\000\000\000"
;
}
#pragma pop
PORT_C_BEGIN
#pragma pop

/* tu file ShopStockErase */
#pragma push
#pragma force_active on
// takes the items from FIRST up to LAST out of the list
void ShopStockErase(It__1 *RESULT, s32 *COUNT, It__1 FIRST, It__1 LAST) {
  LinkData *NODE;

  if (FIRST.n == LAST.n) {
    *RESULT = LAST;
    return;
  }
  NODE = LAST.n->PREV;
  FIRST.n->PREV->NEXT = NODE->NEXT;
  NODE->NEXT->PREV = FIRST.n->PREV;
  while (FIRST.n != LAST.n) {
    ItemSlotDestroy((ItemSlot *)FIRST.n->DATA, -1);
    NODE = FIRST.n;
    FIRST.n = NODE->NEXT;
    __dl__FPv(NODE);
    *COUNT -= 1;
  }
  *RESULT = LAST;
}
#pragma pop

/* tu file ShopStockInsert */
#pragma push
#pragma push
#pragma use_lmw_stmw on
PORT_C_END
#pragma cplusplus on

extern "C" {
#ifdef PORT_GAME_SDK
void fprintf(void *f, const char *fmt, ...);
void abort(void);
#endif
void *ItemCopy(void *TARGET, const void *SOURCE);
#ifdef PORT_GAME_SDK
#include <ansi_files.h>
#endif
}

#ifdef __MWERKS__
struct Val {
  ItemSlot SLOT;
};
#endif

inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }

#ifdef __MWERKS__
struct Node__2 {
  Node__2 *prev;
  Node__2 *next;
  Val val;
};
#else
typedef WeaponItemNode Node__2;
#endif

// frees a new node if its item can't be copied
struct Holder {
  void *ALLOCATOR;
  Node__2 *ITEM_NODE;
  Holder(void *OWNER, Node__2 *HELD) : ALLOCATOR(OWNER), ITEM_NODE(HELD) {}
  ~Holder() {
    if (ITEM_NODE) {
      (*(void (*)(void *OBJECT))&__dl__FPv)(ITEM_NODE);
    }
  }
  Node__2 *release() {
    Node__2 *HELD = ITEM_NODE;
    ITEM_NODE = 0;
    return HELD;
  }
};

struct Iter {
  Node__2 *ITEM_NODE;
};

static inline Node__2 *new_node(void) {
  Node__2 *ITEM_NODE = (Node__2 *)(*(void *(*)(u32 SIZE))&__nw__FUl)(sizeof(Node__2));
  if (ITEM_NODE == 0) {
    fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), (*(char (*)[])&lbl_802839D0) + 0x51F);
    abort();
  }
  return ITEM_NODE;
}

static inline void link_before(Node__2 *PLACE, Node__2 *ITEM_NODE) {
  PLACE->prev->next = ITEM_NODE;
  ITEM_NODE->prev = PLACE->prev;
  PLACE->prev = ITEM_NODE;
  ITEM_NODE->next = PLACE;
}

#pragma force_active on
// puts a copy of an item into the list before PLACE
extern "C" void ShopStockInsert(Iter *RESULT, LinkList *LIST, Iter *PLACE, const Val *VALUE) {
  void *END = &LIST->END;
  Holder HOLDER(END, new_node());
  Val *COPY = &HOLDER.ITEM_NODE->val;
  if (COPY) {
    ItemCopy(COPY, VALUE);
  }
  Node__2 *ITEM_NODE;
  link_before(PLACE->ITEM_NODE, ITEM_NODE = HOLDER.release());
  LIST->COUNT++;
  RESULT->ITEM_NODE = ITEM_NODE;
}
#ifndef __MWERKS__
static void appendWeaponItem(LinkList *LIST, const ItemSlot &ITEM) {
  Iter RESULT;
  Iter POSITION = { (Node__2 *)&LIST->END };
  Val VALUE = { ITEM };
  ShopStockInsert(&RESULT, LIST, &POSITION, &VALUE);
}
#endif
#pragma pop
PORT_C_BEGIN
#pragma pop
PORT_C_END
