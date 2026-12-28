#include "m2c/m2c_prelude.h"
#include "game/event/event_pad.h"
#include "game/map/game_state.h"
#include "game/bases/bases_work.h"
#include "game/native_vtbl.h"
#include "game/bases/help_line_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_record.h"
#include "game/unit/unit_lists.h"
#include "game/system/pad_record.h"
#include "game/map/mind_record.h"
#include "game/item/convoy_items.h"
#include "game/menu/help_window_record.h"
#include "game/bases/item_list_last_tab.h"
#include "game/event/talk_state.h"
#include "game/game_new.h"
#include "game/item/item_ids.h"
#include "game/item/item_slot.h"
#include "game/menu/menu_prompts.h"
#include "game/menu/prompt_menu.h"
#include "game/unit/skill_ids.h"
#include "game/unit/unit_ids.h"
#include "game/proto/text_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_has_beast_accessory.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/event_functions.h"
#include "game/proto/event_functions_apart_2.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"
#include "game/proto/bases_functions.h"
#include "game/proto/unit_transform.h"
#include "game/proto/window_slides.h"
#include "game/proto/item_accessors.h"
#include "game/proto/proc.h"
#include "game/proto/item.h"
#include "game/proto/menu.h"
#include "game/proto/unit_stats.h"
#include "game/proto/tex_db.h"
#include "game/proto/sound_manager.h"
#include "game/proto/help_window.h"
#include "game/proto/unit_motion.h"
#include "game/proto/secondhand_shop.h"
#include "game/proto/window_find.h"
#pragma cplusplus on
#include "game/menu/ui_constructors.h"
#define HELP_LINE_ONE lbl_803791E0
#include "game/bases/bases_help_window.h"
#include "game/menu/elem_list.h"
#include "game/bases/help_line.h"
#include "game/bases/item_grid_classes.h"
#ifdef __MWERKS__
#include "game/bases/item_grid_native.h"
#endif
#include "game/pos_xy.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the secondhand shop of the base (BasesSecondhandProc): one list with the items of the whole army, those of the units and of the
// convoy. the shop pays half of what an item is worth

// the strings of the file and those before it, in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "BasesSecondhandShopProc";
  P[8] = "MESS_SSHOP_NAME";
  P[9] = "MESS_SSHOP_WELCOME";
  P[10] = "MESS_SSHOP_ASK_WHICH";
  P[11] = "MESS_SSHOP_ASK_OTHER_YES";
  P[12] = "MESS_SSHOP_ASK_OTHER_NO";
  P[13] = "MESS_SSHOP_ASK_CONFIRM";
  P[14] = "MESS_SSHOP_REJECT_VALUABLE";
  P[15] = "MESS_SSHOP_REJECT_VALUABLE_NEXT";
  P[16] = "MESS_SSHOP_THANKS";
  P[17] = "MESS_SSHOP_HELP00";
  P[18] = "MESS_SSHOP_HELP01";
  P[19] = "MESS_SSHOP_HELP02";
  P[20] = "MESS_SSHOP_HELP03";
  P[21] = "MESS_SSHOP_HELP04";
  P[22] = "MESS_SSHOP_EXIT";
  P[23] = "AmulMetamorDesc";
  P[24] = "SFX_SYS_MSG_OK1";
  P[25] = "MMM_SELL";
  P[26] = "MMM_DENIAL";
  P[27] = "SFX_SYS_SELECT1";
  P[28] = "SFX_SYS_CANCEL1";
  P[29] = "";
  P[30] = "window/icon.tpl";
  P[31] = "basic_string::length error.  Resizing out of range\012";
  P[32] = "Memory allocation failure";
}

// the labels of its script SecondhandShopScript
typedef enum SecondhandLabel {
  SELL_AT_WELCOME = 1,
  SELL_AT_SHOW_ITEMS,
  // waits for a choice, then for the answer to "sell it or not"
  SELL_AT_CHOOSE_ITEM,
  // no command leads here
  SELL_AT_NOTHING,
  SELL_AT_VALUABLE,
  SELL_AT_LEAVE
} SecondhandLabel;

typedef enum SecondhandWindowId {
  SELL_GRID_ID,
  // price and gold
  SELL_PRICE_ID
} SecondhandWindowId;

// the index into HELP of the messages, the line at the bottom
typedef enum SecondhandHelp {
  SELL_HELP_ITEMS,
  SELL_HELP_CONFIRM,
  SELL_HELP_WELCOME,
  SELL_HELP_VALUABLE,
  SELL_HELP_THANKS
} SecondhandHelp;

// windows slide in from the right edge and out to it
#define OFF_SCREEN 0x260

extern "C" {
extern ProcWord SecondhandShopScript[];
extern SecondhandShopText SecondhandShopTexts;
extern ProcWord SoldBandScript[];
void BMSetMoney(void *STATE, s32 MONEY);
void ItemListSort(Ctor8017B60C *GRID);
void WindowsDraw(BasesListProc *PROC);
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
u32 strlen(const char *TEXT);
u8 BMHasConvoy(void *STATE);
void ItemListAdd(Ctor8017B60C *GRID, ItemSlot *SLOT, Unit802BB9C4 *UNIT);
#else
s32 BMHasConvoy(void *STATE);
#endif
}

// the shop pays half
static inline s32 price_of(ItemSlot *SLOT) {
  return (ItemGetWorth(SLOT) >> 1) & 0x7FFF;
}

static inline void set_help_line(BasesSecondhandProc *PROC, const char *KEY) {
  V8029C298 *HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, KEY);
  }
}

static inline void set_sell_help(BasesSecondhandProc *PROC, s32 INDEX) {
  set_help_line(PROC, PROC->W.DATA->HELP[INDEX]);
}

static inline u32 pressed_buttons(void) {
  return PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
}

#pragma use_lmw_stmw on
#pragma force_active on
extern "C" {
// opens the shop
void *SecondhandShopOpen(void *PARENT) {
  BasesSecondhandProc *PROC;
  if (PARENT != NULL) {
    PROC = PROC_VIEW_OF(BasesSecondhandProc, ProcStartBlocking(SecondhandShopScript, (Proc802B0BB8 *)PARENT));
  } else {
    PROC = PROC_VIEW_OF(BasesSecondhandProc, ProcStart(SecondhandShopScript, (Proc802B0BB8 *)PARENT));
  }
  if (PROC != NULL) {
    WindowListInit(BASES_LIST_OF(PROC));
    PROC->W.WINDOW = 0;
    PROC->W.DATA = &SecondhandShopTexts;
  }
  return PROC;
}

// the script SoldBandScript runs when a laguz sells the band that keeps it in beast form. this is its last step
void SoldBandEnd(void) {
}

// its second step, after the animation of a transformation
void SoldBandTransformed(void) {
  UnitTransform(lbl_802F99A8.TARGET);
}

#define IN_BEAST_FORM 1
#define WEARS_BAND 2
// its first step: the unit changes back. one that isn't in beast form with a band would transform instead
void SoldBandChangeBack(void *PROC) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.TARGET;
  u8 STATE = 0;

  if (UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE)) {
    STATE |= IN_BEAST_FORM;
  }
  if ((u8)UnitHasBeastAccessory(UNIT)) {
    STATE |= WEARS_BAND;
  }
  switch (STATE) {
  case IN_BEAST_FORM | WEARS_BAND:
    UnitChangeBack(UNIT);
    ProcGoto((Proc802B0BB8 *)PROC, 6);
    break;
  case 0:
  case IN_BEAST_FORM:
  case WEARS_BAND:
  default:
    MuTransformOpenHurried(UNIT, PROC);
    break;
  }
}

// draws the shop on every tick
void SecondhandShopDraw(BasesListProc *PROC) {
  WindowsDraw(PROC);
}

// the end of the shop
void SecondhandShopClose(BasesSecondhandProc *PROC) {
  V80299D84 *GRID;

  TALK_STATE[0] &= ~0x10;
  if (PROC != NULL) {
    GRID = (V80299D84 *)PROC->W.WINDOW;
    if (GRID != NULL) {
      if (--GRID->REFERENCES == 0) {
        delete GRID;
      }
      PROC->W.WINDOW = 0;
    }
    WindowListDestroy((ElemListObj *)PROC, 0);
  }
}

// waits for a or b before the shop closes
void SecondhandShopLeaveWait(Proc802B0BB8 *PROC) {
  if (!event_has_input()) {
    if (pressed_buttons() & (PAD_KEY_A | PAD_KEY_B)) {
      SFXPlay("SFX_SYS_MSG_OK1", 100);
      ProcWake(PROC);
    }
  }
}

// the shop says goodbye
void SecondhandShopSayGoodbye(BasesSecondhandProc *PROC) {
  TalkContinueForScript(PROC->W.DATA->THANKS);
  set_sell_help(PROC, SELL_HELP_THANKS);
}

// waits after "i can't take something that valuable"
void SecondhandShopRefusedWait(BasesSecondhandProc *PROC) {
  WindowRaise(BASES_LIST_OF(PROC), WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0));
  if (!event_has_input()) {
    if (pressed_buttons() & (PAD_KEY_A | PAD_KEY_B)) {
      WindowRaise(BASES_LIST_OF(PROC), PROC->W.WINDOW);
      TalkContinueForScript(PROC->W.DATA->REJECT_VALUABLE_NEXT);
      SFXPlay("SFX_SYS_MSG_OK1", 100);
      ProcWake(PROC_OF(PROC));
    }
  }
}

void SecondhandShopNothing(void) {
}

// the answer: takes the item out of the bag or the convoy and pays for it
void SecondhandShopTakeAnswer(BasesSecondhandProc *PROC) {
  ItemSlot *SLOT;
  Unit802BB9C4 *UNIT;
  Ctor8017B60C *GRID;
  ItemGridSelection *ROW;

  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES: {
    GRID = static_cast<Ctor8017B60C *>(PROC->W.WINDOW);
    ROW = ItemListSelected(GRID);
    SLOT = ROW->ITEM;
    UNIT = ROW->UNIT;
    BMSetMoney(&lbl_8033A708, lbl_8033A708.GOLD + price_of(SLOT));
    GRID->item_tab(*SLOT);
    if (SLOT->EQUIPPED) {
      // without its band a laguz changes back
      if ((*ItemGetFlags(SLOT) & ITEM_BEASTSAMUL) && (UNIT->FLAGS & UNIT_BEAST_ACCESSORY)) {
        SLOT->EQUIPPED = 0;
        lbl_802F99A8.TARGET = UNIT;
        ProcStartBlocking(SoldBandScript, PROC_OF(PROC));
      }
    }
    ItemSlotClear(SLOT);
    if (UNIT != NULL) {
      UnitCloseItemGaps(UNIT);
      ItemListRefreshUnit(GRID, UNIT);
      MuBlendOpen(UNIT, 0, 2, 0);
    } else {
      ItemListRemove(GRID, SLOT);
    }
    ItemListSort(GRID);
    ItemListClampSelection(GRID);
    TalkContinueForScript(PROC->W.DATA->ASK_OTHER_YES);
    set_sell_help(PROC, SELL_HELP_ITEMS);
    ProcGoto(PROC_OF(PROC), SELL_AT_CHOOSE_ITEM);
    break;
  }
  case PROMPT_NO:
    TalkContinueForScript(PROC->W.DATA->ASK_OTHER_NO);
    set_sell_help(PROC, SELL_HELP_ITEMS);
    ProcGoto(PROC_OF(PROC), SELL_AT_CHOOSE_ITEM);
    break;
  }
}

// asks whether to sell it
void SecondhandShopAsk(BasesSecondhandProc *PROC) {
  port_open_shop_prompt(PROC_OF(PROC), "MMM_SELL", "MMM_DENIAL");
  set_sell_help(PROC, SELL_HELP_CONFIRM);
}
}

#ifdef __MWERKS__
typedef PtCopy GridPoint;
#else
typedef CtorSize GridPoint;
#endif

static inline void slide_out(BasesSecondhandProc *PROC, V8029C298 *WINDOW, const Pos &POSITION) {
  WindowSlideOut(PROC, WINDOW, &POSITION, 0);
}

extern "C" {
// the choice of an item. a sells it, y opens and closes its help, b leaves the shop
void SecondhandShopChooseItem(BasesSecondhandProc *PROC) {
  Ctor8017B60C *GRID = static_cast<Ctor8017B60C *>(PROC->W.WINDOW);
  ItemGridSelection *ROW = ItemListSelected(GRID);
  V802A031C *PRICE;
  u32 PRESSED;

  GRID->SHOW_CURSOR = 1;
  WindowsInput(BASES_LIST_OF(PROC));
  // an open help follows the hand
  if (ROW != ItemListSelected(GRID)) {
    ROW = ItemListSelected(GRID);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      if (ROW != NULL) {
        GridPoint HAND = GRID->selection_position();
        HelpGoToItem(&lbl_8033AD68, ROW->ITEM, (f32)HAND.x, (f32)HAND.y);
      } else {
        HelpClose(&lbl_8033AD68);
      }
    }
  }
  PRICE = static_cast<V802A031C *>(WindowFind(BASES_LIST_OF(PROC), SELL_PRICE_ID, 0));
  PRICE->SELECTED = ROW != NULL ? ROW->ITEM->ITEM : 0;
  if (!event_has_input()) {
    PRESSED = pressed_buttons();
    if ((PRESSED & PAD_KEY_A) && ROW != NULL && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      ItemSlot *SLOT = ROW->ITEM;
      SFXPlay("SFX_SYS_SELECT1", 100);
      if (*ItemGetFlags(SLOT) & ITEM_VALUABLE) {
        TalkContinueForScript(PROC->W.DATA->REJECT_VALUABLE);
        const char *KEY = PROC->W.DATA->HELP[SELL_HELP_VALUABLE];
        set_help_line(PROC, KEY);
        ProcGoto(PROC_OF(PROC), SELL_AT_VALUABLE);
      } else {
        MessageSetVariableNumber(0, price_of(SLOT));
        TalkContinueForScript(PROC->W.DATA->ASK_CONFIRM);
        ProcWake(PROC_OF(PROC));
      }
    } else if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68) && ROW != NULL) {
      GridPoint HAND = GRID->selection_position();
      HelpOpenItem(&lbl_8033AD68, PROC_OF(PROC), ROW->ITEM, (f32)HAND.x, (f32)HAND.y);
      lbl_8033AD68.FLAGS |= lbl_803770D4;
    } else if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
      HelpClose(&lbl_8033AD68);
    } else if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      GRID->SHOW_CURSOR = 0;
      slide_out(PROC, PRICE, Pos(OFF_SCREEN, PRICE->TOP));
      ProcGoto(PROC_OF(PROC), SELL_AT_LEAVE);
      SFXPlay("SFX_SYS_CANCEL1", 100);
    }
  }
}

// shows the list and the window with the price
void SecondhandShopShowItems(BasesSecondhandProc *PROC) {
  V802A031C *PRICE;
  Ctor8017B60C *GRID;

  GRID = static_cast<Ctor8017B60C *>(WindowFind(BASES_LIST_OF(PROC), SELL_GRID_ID, 0));
  if (GRID == NULL) {
    GRID = static_cast<Ctor8017B60C *>(PROC->W.WINDOW);
    WindowAdd(BASES_LIST_OF(PROC), GRID);
  }
  if (GRID->LEFT != 0x108) {
    Pos POSITION(0x108, GRID->TOP);
    WindowSlideIn(PROC, GRID, &POSITION, 0);
  }
  if (WindowFind(BASES_LIST_OF(PROC), SELL_PRICE_ID, 0) == NULL) {
    PRICE = new V802A031C();
    PRICE->ID = SELL_PRICE_ID;
    PRICE->MOVE_TICKS = 8;
    if (ItemListSelected(GRID)) {
      PRICE->SELECTED = ItemListSelected(GRID)->ITEM->ITEM;
    }
    WindowAdd(BASES_LIST_OF(PROC), PRICE);
    Pos POSITION(0x158, PRICE->TOP);
    WindowSlideIn(PROC, PRICE, &POSITION, 0);
  }
  WindowRaise(BASES_LIST_OF(PROC), GRID);
  set_sell_help(PROC, SELL_HELP_ITEMS);
}
}

#ifdef __MWERKS__
#define SELL_GRID(PROC) ((Ctor8017B60C *)(PROC)->W.WINDOW)

static inline void add_items(Ctor8017B60C *GRID, Unit802BB9C4 *UNIT) {
  ItemSlot *SLOT;
  for (s32 i = 0; i < 4; i++) {
    SLOT = UnitGetItem(UNIT, i);
    if (SLOT->ITEM == 0) {
      break;
    }
    ItemListAdd(GRID, SLOT, UNIT);
  }
  for (s32 i = 0; i < 4; i++) {
    SLOT = &(&UNIT->ITEMS[4])[i];
    if (SLOT->ITEM == 0) {
      break;
    }
    ItemListAdd(GRID, SLOT, UNIT);
  }
}

static inline void add_army(Ctor8017B60C *GRID, s32 FACTION) {
  Unit802BB9C4 *UNIT;
  for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION].first; UNIT != NULL; UNIT = UNIT->NEXT) {
    add_items(GRID, UNIT);
  }
}

static inline void add_convoy(Ctor8017B60C *GRID) {
  s32 i;
  for (i = 0; i < CONVOY_SLOTS; i++) {
    if (CONVOY_ITEMS[i].ITEM != 0) {
      ItemListAdd(GRID, &CONVOY_ITEMS[i], 0);
    }
  }
}
#endif

static inline void welcome(BasesSecondhandProc *PROC) {
  TalkOpen((char *)PROC->W.DATA->WELCOME, PROC_OF(PROC));
  set_sell_help(PROC, SELL_HELP_WELCOME);
}

extern "C" {
// makes the list with the items of the player's units, of those that are absent and of the convoy
void SecondhandShopWelcome(BasesSecondhandProc *PROC) {
#ifdef __MWERKS__
  void *GRID = __nw__FUl(sizeof(ItemGridTabWindowNative));
  if (GRID != NULL) {
    GRID = SecondhandGridConstruct((Win8017B60C *)GRID, 0x108, 0x84, 0x138, 0xC4, 0x1F4);
  }
  PROC->W.WINDOW = GRID;
  if (SELL_GRID(PROC) != NULL) {
    SELL_GRID(PROC)->REFERENCES++;
  }
  SELL_GRID(PROC)->ID = SELL_GRID_ID;
  SELL_GRID(PROC)->MOVE_TICKS = 8;
  SELL_GRID(PROC)->ITEMS_Y = 10;
  add_army(SELL_GRID(PROC), FACTION_PLAYER);
  add_army(SELL_GRID(PROC), FACTION_ABSENT);
  if (BMHasConvoy(&lbl_8033A708)) {
    add_convoy(SELL_GRID(PROC));
  }
  ItemListSort(SELL_GRID(PROC));
  SELL_GRID(PROC)->PORTRAIT = 3;
  SELL_GRID(PROC)->SHOW_CURSOR = 0;
  SELL_GRID(PROC)->restore_tab();
  WindowAdd(BASES_LIST_OF(PROC), SELL_GRID(PROC));
#else
  SecondhandItemGridWindow *GRID = new SecondhandItemGridWindow(0x108, 0x84, 0x138, 0xC4, 0x1F4);
  PROC->W.WINDOW = GRID;
  if (GRID == NULL) return;
  GRID->REFERENCES++;
  GRID->ID = SELL_GRID_ID;
  GRID->MOVE_TICKS = 8;
  GRID->ITEMS_Y = 10;
  GRID->append_group(FACTION_PLAYER);
  GRID->append_group(FACTION_ABSENT);
  if (BMHasConvoy(&lbl_8033A708)) GRID->append_convoy();
  GRID->sort();
  GRID->PORTRAIT = 3;
  GRID->SHOW_CURSOR = 0;
  // the tab the last list was on
  GRID->select_tab(lbl_80375D90);
  WindowAdd(BASES_LIST_OF(PROC), GRID);
#endif
  welcome(PROC);
}

// makes the line at the bottom
void SecondhandShopInit(BasesSecondhandProc *PROC) {
#ifdef __MWERKS__
  V8029DD78 *HELP = (V8029DD78 *)__nw__FUl(sizeof(V8029DD78));
  if (HELP != NULL) {
    init_help_line(HELP, 0x5A);
  }
  HELP->ID = HELP_LINE_ID;
  HELP->ALIGN = LABEL_CENTER;
  StrAssignChars(&HELP->LABEL, (sptr)"", strlen(""));
  HELP->DRAW_FLAGS |= 0x10;
  HELP->STYLE = 1;
  WindowAdd(BASES_LIST_OF(PROC), HELP);
#else
  BasesHelpWindow *HELP = new BasesHelpWindow(0x5A, lbl_803791E0);
  WindowAdd(BASES_LIST_OF(PROC), HELP);
#endif
  set_sell_help(PROC, SELL_HELP_WELCOME);
}

PORT_SECTION(".data") ProcWord SecondhandShopScript[45] = {
  0x00012103, 0x00000000,
  0x00002003, (ProcWord)"BasesSecondhandShopProc",
  0x00002004, (ProcWord)&SecondhandShopClose,
  0x0000100A,
  0x00002005, (ProcWord)&SecondhandShopDraw,
  0x00022103, 0x000000C8,
  0x00001001,
  0x0000200F, (ProcWord)&SecondhandShopInit,
  // SELL_AT_WELCOME
  0x00011001,
  0x0000200F, (ProcWord)&SecondhandShopWelcome,
  0x00001104,
  // SELL_AT_SHOW_ITEMS
  0x00021001,
  0x0000200F, (ProcWord)&SecondhandShopShowItems,
  // SELL_AT_CHOOSE_ITEM
  0x00031001,
  0x0000201A, (ProcWord)&SecondhandShopChooseItem,
  0x0000200F, (ProcWord)&SecondhandShopAsk,
  0x0000200F, (ProcWord)&SecondhandShopTakeAnswer,
  // SELL_AT_NOTHING
  0x00041001,
  0x0000200F, (ProcWord)&SecondhandShopNothing,
  0x0003100C,
  // SELL_AT_VALUABLE
  0x00051001,
  0x0000201A, (ProcWord)&SecondhandShopRefusedWait,
  0x0002100C,
  // SELL_AT_LEAVE
  0x00061001,
  0x0000200F, (ProcWord)&SecondhandShopSayGoodbye,
  0x0000201A, (ProcWord)&SecondhandShopLeaveWait,
  0x00032102, 0x000000C8,
  0x00001104,
  0x00000000
};

PORT_SECTION(".data") SecondhandShopText SecondhandShopTexts = {
  "MESS_SSHOP_NAME",
  "MESS_SSHOP_WELCOME",
  "MESS_SSHOP_ASK_WHICH",
  "MESS_SSHOP_ASK_OTHER_YES",
  "MESS_SSHOP_ASK_OTHER_NO",
  "MESS_SSHOP_ASK_CONFIRM",
  "MESS_SSHOP_REJECT_VALUABLE",
  "MESS_SSHOP_REJECT_VALUABLE_NEXT",
  "MESS_SSHOP_THANKS",
  {"MESS_SSHOP_HELP00", "MESS_SSHOP_HELP01", "MESS_SSHOP_HELP02", "MESS_SSHOP_HELP03", "MESS_SSHOP_HELP04"},
  "MESS_SSHOP_EXIT"
};

// for a laguz that sells the band it wears
PORT_SECTION(".data") ProcWord SoldBandScript[10] = {
  0x00002003, (ProcWord)"AmulMetamorDesc",
  0x0000200F, (ProcWord)&SoldBandChangeBack,
  0x0000200F, (ProcWord)&SoldBandTransformed,
  0x0000200F, (ProcWord)&SoldBandEnd,
  0x00061001,
  0x00000000
};

PORT_SECTION(".sdata2") const f32 lbl_803791E0 = 1.0f;
}
