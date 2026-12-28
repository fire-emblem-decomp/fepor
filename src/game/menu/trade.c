#include "m2c/m2c_prelude.h"
#include "game/system/ease_types.h"
#include "game/menu/trade_work.h"
#include "game/system/proc_record.h"
#include "game/system/global_destructors.h"
#include "game/game_new.h"
#include "game/item/item_slot_runtime.h"
#include "game/proto/unit_can_use_or_consume.h"
#include "game/proto/unit_equip_weapon.h"
#include "game/proto/unit_functions.h"
#include "game/proto/item_draw.h"
PORT_C_BEGIN
#include "game/menu/trade_cells.h"
#include "game/map/game_state.h"
#include "game/unit/unit_record.h"
#include "game/system/pad_record.h"
#include "game/map/mind_record.h"
#include "game/menu/help_window_record.h"
#include "game/menu/menu_result.h"
#include "game/item/item_record.h"
#include "game/item/item_slot.h"
#include "game/map/mind_ids.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_stats.h"
#include "game/proto/proc.h"
#include "game/proto/trade.h"
#include "game/proto/sound_manager.h"
#include "game/proto/help_window.h"

// the trade screen: two units side by side, each with eight slots, four for weapons and four for the rest. on the map it is E_Trade,
// from the base E_TradeFromBases. an item is picked, then the slot it changes places with

#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings of the file and those before it, in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "Terminate";
  P[8] = "Skip";
  P[9] = "Opened";
  P[10] = "Mine";
  P[11] = "Fragile";
  P[12] = "Unused";
  P[13] = "Torch";
  P[14] = "Shooter";
  P[15] = "Unused2";
  P[16] = "Pit";
  P[17] = "Rock";
  P[18] = "Tmp";
  P[19] = "DoorOpened";
  P[20] = "RoofOpened";
  P[21] = "TBoxOpened";
  P[22] = "VillageVisited";
  P[23] = "VillageDestroyed";
  P[24] = "FalledPit";
  P[25] = "FalledRock";
  P[26] = "Animated";
  P[27] = "Hide";
  P[28] = "E_Trade";
  P[29] = "E_TradeFromBases";
  P[30] = "MW_IPTR";
  P[31] = "SFX_SYS_SELECT1";
  P[32] = "SFX_SYS_CANCEL1";
  P[33] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
}

extern ProcWord TRADE_SCRIPT[];
extern ProcWord TRADE_FROM_BASES_SCRIPT[];

ItemSlot *ItemAssign(ItemSlot *TO, ItemSlot *FROM);
ItemSlot *ItemSlotConstruct(ItemSlot *SLOT);
ItemSlot *ItemSlotDestroy(ItemSlot *SLOT, s16 FREE);
u64 *ItemGetFlags(void *SLOT);
void *MessageGet(char *KEY, s32 ARG);
void ItemSlotClear(void *SLOT);
void CtrlInfoSlideOut(void);

void TradeSwap(TradeProc *TRADE);
void TradePlaceMoveHand(TradeProc *TRADE);
void TradePickMoveHand(TradeProc *TRADE);
void TradeStartPicking(TradeProc *TRADE);
void TradeTick(TradeProc *TRADE);
void TradeDraw(TradeProc *TRADE);

// the labels of the two scripts
enum TradeLabel { TRADE_PICK, TRADE_PLACE, TRADE_END, TRADE_WAIT };

// what the table has
#define TRADERS 2
#define TRADE_SLOTS 8
#define TRADE_WEAPONS 4

// the fade takes this long
#define TRADE_FADE_TICKS 4

#pragma push
// finds out which slots the hand can go to, those with an item
static inline void find_items(Cell (*TABLE)[TRADE_SLOTS], TradeProc *TRADE) {
  Cell (*ROW)[TRADE_SLOTS];
  Cell *CELL;
  s32 i;
  s32 j;

  ROW = TABLE;
  for (i = 0; i < TRADERS; i++, ROW++) {
    CELL = *ROW;
    for (j = 0; j < TRADE_SLOTS; CELL++, j++) {
      if (j < TRADE_WEAPONS && TRADE->W.NO_WEAPONS != 0) {
        CELL->ACTIVE = 0;
      } else {
        CELL->ACTIVE = CELL->REF.ITEM != 0;
      }
    }
  }
}

static inline s8 first_item(Cell (*TABLE)[TRADE_SLOTS], s32 ROW) {
  s32 i;
  for (i = 0;; i++) {
    if (i >= TRADE_SLOTS) {
      i = -1;
      break;
    }
    if (TABLE[ROW][i].ACTIVE != 0) {
      break;
    }
  }
  return i;
}

// body inlined into the entry so its locals become temps
#pragma inline_max_size(1024)
static inline void set_up(TradeProc *TRADE, u8 PANEL_ALPHA, s8 ROW, s8 COLUMN) {
  void *UNIT = lbl_802F99A8.UNIT;
  void *TARGET = lbl_802F99A8.TARGET;
  Cell (*TABLE)[TRADE_SLOTS];
  Cell (*CELLS)[TRADE_SLOTS];
  Cell *CELL;
  s32 i;
  s32 j;

  TRADE->W.UNIT = (Unit802BB9C4 *)UNIT;
  TRADE->W.TARGET = (Unit802BB9C4 *)TARGET;
  TRADE->W.HAND_X = TRADE->W.HAND_Y = -1;
  TRADE->W.PLACING = TRADE->W.CHANGED = 0;
  TABLE = TRADE_CELLS;
  CELLS = TABLE;
  for (i = 0; i < TRADERS; i++, CELLS++) {
    for (j = 0, CELL = *CELLS; j < TRADE_SLOTS; j++, CELL++) {
      CELL->X = 30;
      CELL->Y = (j & 3) * 28 + 113;
      if (i != 0) {
        CELL->X += 280;
      }
      if (j >= TRADE_WEAPONS) {
        CELL->Y += 136;
      }
      if (i != 0) {
        ItemAssign(&CELL->REF, UnitGetItemChecked(TRADE->W.TARGET, j));
      } else {
        ItemAssign(&CELL->REF, UnitGetItemChecked(TRADE->W.UNIT, j));
      }
    }
  }
  TRADE->W.NO_WEAPONS = 0;
  UnitNoteBeastAccessory(TRADE->W.UNIT);
  UnitNoteBeastAccessory(TRADE->W.TARGET);
  find_items(TABLE, TRADE);
  TRADE->W.ROW = 0;
  TRADE->W.COLUMN = first_item(TABLE, 0);
  if (TRADE->W.COLUMN < 0) {
    TRADE->W.ROW = 1;
    TRADE->W.COLUMN = first_item(TABLE, 1);
  }
  TRADE->W.OLD_ROW = 0;
  TRADE->W.OLD_COLUMN = 0;
  CtrlInfoSlideOut();
  lbl_8033A708.F51D = HINT_15;
  TRADE->W.FADE = TRADE_FADES_IN;
  TRADE->W.PANEL_ALPHA = PANEL_ALPHA;
  // an item was picked before
  if (ROW >= 0) {
    TRADE->W.FADE = TRADE_SHOWN;
    TRADE->W.PLACING = 0;
    find_items(TABLE, TRADE);
    TRADE->W.ROW = ROW;
    TRADE->W.COLUMN = COLUMN;
    ProcGoto((Proc802B0BB8 *)TRADE, TRADE_PLACE);
  }
}

#pragma use_lmw_stmw on
#pragma force_active on
// opens the trade screen of the base for the two units of the mind. from ROW 0 on it starts with the item in that place picked
void TradeOpenFromBases(void *PARENT, u8 PANEL_ALPHA, s8 ROW, s8 COLUMN) {
  TradeProc *TRADE = (TradeProc *)ProcStartBlocking(TRADE_FROM_BASES_SCRIPT, (Proc802B0BB8 *)PARENT);
  set_up(TRADE, PANEL_ALPHA, ROW, COLUMN);
}
#pragma pop

#pragma push
#pragma inline_max_size(1024)
static inline void set_up_on_map(TradeProc *TRADE) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  Unit802BB9C4 *TARGET = lbl_802F99A8.TARGET;
  Cell (*TABLE)[TRADE_SLOTS];
  Cell (*CELLS)[TRADE_SLOTS];
  Cell *CELL;
  s32 i;
  s32 j;

  TRADE->W.UNIT = UNIT;
  TRADE->W.TARGET = TARGET;
  TRADE->W.HAND_X = TRADE->W.HAND_Y = -1;
  TRADE->W.PLACING = TRADE->W.CHANGED = 0;
  TABLE = TRADE_CELLS;
  CELLS = TABLE;
  for (i = 0; i < TRADERS; i++, CELLS++) {
    for (j = 0, CELL = *CELLS; j < TRADE_SLOTS; j++, CELL++) {
      CELL->X = 30;
      CELL->Y = (j & 3) * 28 + 113;
      if (i != 0) {
        CELL->X += 280;
      }
      if (j >= TRADE_WEAPONS) {
        CELL->Y += 136;
      }
      if (i != 0) {
        ItemAssign(&CELL->REF, UnitGetItemChecked(TRADE->W.TARGET, j));
      } else {
        ItemAssign(&CELL->REF, UnitGetItemChecked(TRADE->W.UNIT, j));
      }
    }
  }
  TRADE->W.NO_WEAPONS = 0;
  UnitNoteBeastAccessory(TRADE->W.UNIT);
  UnitNoteBeastAccessory(TRADE->W.TARGET);
  find_items(TABLE, TRADE);
  TRADE->W.ROW = 0;
  TRADE->W.COLUMN = first_item(TABLE, 0);
  if (TRADE->W.COLUMN < 0) {
    TRADE->W.ROW = 1;
    TRADE->W.COLUMN = first_item(TABLE, 1);
  }
  TRADE->W.OLD_ROW = 0;
  TRADE->W.OLD_COLUMN = 0;
  CtrlInfoSlideOut();
  lbl_8033A708.F51D = HINT_15;
  TRADE->W.FADE = TRADE_FADES_IN;
  PROC_OF(TRADE)->TIMER = TRADE_FADE_TICKS;
  TRADE->W.PANEL_ALPHA = 154;
  // the command was given on an item, which counts as picked
  if (lbl_802F99A8.MODE == MIND_ITEM_TRADE) {
    PadForget(PLAYER_PAD, PAD_KEY_A);
    TRADE->W.ROW = 0;
    TRADE->W.COLUMN = lbl_802F99A8.SLOT;
    ProcGoto(PROC_OF(TRADE), TRADE_WAIT);
  }
}

#pragma use_lmw_stmw on
#pragma force_active on
// opens the trade screen on the map
void TradeOpen(Proc802B0BB8 *PARENT) {
  TradeProc *TRADE = PROC_VIEW_OF(TradeProc, ProcStartBlocking(TRADE_SCRIPT, PARENT));
  set_up_on_map(TRADE);
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
static inline void give_items(TradeProc *TRADE) {
  s32 i;
  for (i = 0; i < 4; i++) {
    UnitSetWeaponSlot(TRADE->W.UNIT, i, &TRADE_CELLS[0][i].REF);
    UnitSetItemSlot(TRADE->W.UNIT, i, &TRADE_CELLS[0][i + TRADE_WEAPONS].REF);
    UnitSetWeaponSlot(TRADE->W.TARGET, i, &TRADE_CELLS[1][i].REF);
    UnitSetItemSlot(TRADE->W.TARGET, i, &TRADE_CELLS[1][i + TRADE_WEAPONS].REF);
  }
}

#pragma force_active on
// the end of the trade: both units get what lies in their slots, and one without a weapon in its hand takes its first. without a
// change the unit can still do something else
void TradeEnd(TradeProc *TRADE) {
  s32 i;
  s32 j;

  if (TRADE->W.CHANGED == 0) {
    lbl_802F99A8.MODE = MIND_NOTHING_TRADED;
    lbl_803754DA = MENU_WAS_CANCELLED;
  } else {
    give_items(TRADE);
    if (UnitGetEquipWepI(TRADE->W.UNIT) < 0) {
      UnitEquipWeapon(TRADE->W.UNIT, -1);
    }
    UnitGetEquipAccI(TRADE->W.UNIT);
    if (UnitGetEquipWepI(TRADE->W.TARGET) < 0) {
      UnitEquipWeapon(TRADE->W.TARGET, -1);
    }
    UnitGetEquipAccI(TRADE->W.TARGET);
    lbl_803754DA = 5;
  }
  TRADE->W.FADE = TRADE_FADES_OUT;
  PROC_OF(TRADE)->TIMER = TRADE_FADE_TICKS;
  for (i = 0; i < TRADERS; i++) {
    for (j = 0; j < TRADE_SLOTS; j++) {
      ItemSlotClear(&TRADE_CELLS[i][j].REF);
      TRADE_CELLS[i][j].ACTIVE = 0;
    }
  }
}
#pragma pop

#pragma push
#pragma force_active on
void TradeSwapStep(TradeProc *TRADE) {
  TradeSwap(TRADE);
}
#pragma pop

#pragma push
#pragma force_active on
// the two items change places. the hand goes back to where the first one came from, or to the last item above that
void TradeSwap(TradeProc *TRADE) {
  extern void TradeCloseGaps();
  ItemSlot MOVED;
  s32 COLUMN;
  s8 ROW;
  Cell *CELL;

  TRADE->W.CHANGED = 1;
  TRADE_CELLS[TRADE->W.ROW][TRADE->W.COLUMN].REF.EQUIPPED = 0;
  TRADE_CELLS[TRADE->W.OLD_ROW][TRADE->W.OLD_COLUMN].REF.EQUIPPED = 0;
  ItemSlotConstruct(&MOVED);
  ItemAssign(&MOVED, &TRADE_CELLS[TRADE->W.ROW][TRADE->W.COLUMN].REF);
  ItemAssign(&TRADE_CELLS[TRADE->W.ROW][TRADE->W.COLUMN].REF, &TRADE_CELLS[TRADE->W.OLD_ROW][TRADE->W.OLD_COLUMN].REF);
  ItemAssign(&TRADE_CELLS[TRADE->W.OLD_ROW][TRADE->W.OLD_COLUMN].REF, &MOVED);
  (*(void (*)(TradeProc *))&(*(void (*)(TradeProc *))&TradeCloseGaps))(TRADE);
  find_items(TRADE_CELLS, TRADE);
  ROW = TRADE->W.OLD_ROW;
  COLUMN = TRADE->W.OLD_COLUMN;
  CELL = &TRADE_CELLS[ROW][COLUMN];
  for (;;) {
    if (COLUMN < 0 || CELL->ACTIVE != 0) {
      break;
    }
    CELL--;
    COLUMN--;
  }
  if (COLUMN - TRADE->W.FIRST_COLUMN >= 0) {
    TRADE->W.ROW = ROW;
    TRADE->W.COLUMN = COLUMN;
  }
  ItemSlotDestroy(&MOVED, -1);
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on

// four slots of one kind that one unit has
typedef struct TradeHalf {
  Cell CELLS[TRADE_WEAPONS];
} TradeHalf;

// moves items up so that no slot between them stays empty
static inline void close_gaps(TradeHalf *HALF) {
  ItemSlot ITEMS[4];
  s32 i;
  s32 COUNT;

  ItemSlotConstruct(&ITEMS[0]);
  ItemSlotConstruct(&ITEMS[1]);
  ItemSlotConstruct(&ITEMS[2]);
  ItemSlotConstruct(&ITEMS[3]);
  for (i = 0; i < 4; i++) {
    ItemSlotClear(&ITEMS[i]);
  }
  for (i = 0, COUNT = 0; i < 4; i++) {
    if (HALF->CELLS[i].REF.ITEM != NULL) {
      ItemAssign(&ITEMS[COUNT++], &HALF->CELLS[i].REF);
    }
    ItemSlotClear(&HALF->CELLS[i].REF);
  }
  for (i = 0; i < COUNT; i++) {
    ItemAssign(&HALF->CELLS[i].REF, &ITEMS[i]);
  }
  ItemSlotDestroy(&ITEMS[3], -1);
  ItemSlotDestroy(&ITEMS[2], -1);
  ItemSlotDestroy(&ITEMS[1], -1);
  ItemSlotDestroy(&ITEMS[0], -1);
}

#pragma force_active on
void TradeCloseGaps(void) {
  close_gaps((TradeHalf *)TRADE_CELLS);
  close_gaps((TradeHalf *)TRADE_CELLS + 1);
  close_gaps((TradeHalf *)TRADE_CELLS + 2);
  close_gaps((TradeHalf *)TRADE_CELLS + 3);
}
#pragma pop

#pragma push
#pragma force_active on
// a claw or a fang stays with its laguz
static inline void show_cannot_trade(TradeProc *TRADE, s32 COLUMN, s32 ROW) {
  HelpOpenNote(TRADE_CELLS[ROW][COLUMN].X, TRADE_CELLS[ROW][COLUMN].Y + 40, MessageGet("MW_IPTR", COLUMN), TRADE);
}

static inline u32 pressed_keys(void) {
  return PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
}

// the player picks the slot the item goes to
void TradePlaceInput(TradeProc *TRADE) {
  u32 PRESSED;
  Cell *CELL;
  u8 IS_FANG;

  TradePlaceMoveHand(TRADE);
  PRESSED = pressed_keys();
  if ((u8)HelpIsOpen(&lbl_8033AD68)) {
    if (PRESSED & (PAD_KEY_B | PAD_KEY_Y)) {
      HelpClose(&lbl_8033AD68);
    }
  } else if (PRESSED & PAD_KEY_A) {
    IS_FANG = 0;
    CELL = &TRADE_CELLS[TRADE->W.ROW][TRADE->W.COLUMN];
    if (CELL->REF.ITEM != 0) {
      if (*ItemGetFlags(&CELL->REF.ITEM) & ITEM_FANG) {
        IS_FANG = 1;
      }
    }
    if (IS_FANG) {
      show_cannot_trade(TRADE, TRADE->W.COLUMN, TRADE->W.ROW);
    } else {
      ProcWake(PROC_OF(TRADE));
      SFXPlay("SFX_SYS_SELECT1", 100);
    }
  } else if (PRESSED & PAD_KEY_B) {
    TRADE->W.ROW = TRADE->W.OLD_ROW;
    TRADE->W.COLUMN = TRADE->W.OLD_COLUMN;
    ProcGoto(PROC_OF(TRADE), TRADE_PICK);
    SFXPlay("SFX_SYS_CANCEL1", 100);
  } else if (PRESSED & PAD_KEY_Y) {
    CELL = &TRADE_CELLS[TRADE->W.ROW][TRADE->W.COLUMN];
    if (CELL->REF.ITEM != 0) {
      HelpOpenItem(&lbl_8033AD68, PROC_OF(TRADE), &CELL->REF, CELL->X, CELL->Y + 40);
      lbl_8033AD68.FLAGS |= lbl_803770D4;
    }
  }
}
#pragma pop

#pragma push
static inline s32 item_above(s32 ROW, s32 COLUMN) {
  for (;;) {
    if (COLUMN < 0 || TRADE_CELLS[ROW][COLUMN].ACTIVE != 0) {
      break;
    }
    COLUMN--;
  }
  return COLUMN;
}

static inline s32 item_above_hand(TradeProc *TRADE, int *ROW) {
  s32 COLUMN = TRADE->W.COLUMN;
  *ROW = TRADE->W.ROW;
  return item_above(*ROW, COLUMN - 1);
}

static inline void find_item_below(s32 ROW, s32 *COLUMN) {
  for (;;) {
    if (*COLUMN >= TRADE_SLOTS) { *COLUMN = -1; break; }
    if (TRADE_CELLS[ROW][*COLUMN].ACTIVE != 0) break;
    (*COLUMN)++;
  }
}

#pragma force_active on
// moves the hand while an item is being placed. it stays with the four slots of the same kind and goes round in them when up or down
// is pressed again
void TradePlaceMoveHand(TradeProc *TRADE) {
  // whether the hand has moved, and the slot below in between
  s32 STATE;
  u32 KEYS;
  u32 PRESSED;
  s32 i;
  int ROW;
  s32 FIRST;
  Cell *CELL;

  STATE = 0;
  KEYS = PLAYER_PAD->trig;
  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  if ((KEYS & PAD_ANY_LEFT) && TRADE->W.ROW == 1) {
    i = TRADE->W.COLUMN;
    for (;;) {
      if (i < 0 || TRADE_CELLS[0][i].ACTIVE != 0) {
        break;
      }
      i--;
    }
    if (i < 0) {
      return;
    }
    TRADE->W.ROW = 0;
    TRADE->W.COLUMN = i;
    STATE = 1;
  }
  // the original makes no sound here
  if ((KEYS & PAD_ANY_RIGHT) && TRADE->W.ROW == 0) {
    i = TRADE->W.COLUMN;
    for (;;) {
      if (i < 0 || TRADE_CELLS[1][i].ACTIVE != 0) {
        break;
      }
      i--;
    }
    if (i < 0) {
      return;
    }
    TRADE->W.ROW = 1;
    TRADE->W.COLUMN = i;
    STATE = 0;
  }
  if (KEYS & PAD_ANY_UP) {
    s32 COLUMN = item_above_hand(TRADE, &ROW);
    FIRST = TRADE->W.FIRST_COLUMN;
    if (COLUMN - FIRST < 0 || COLUMN - FIRST > 3) {
      if (!(PRESSED & PAD_ANY_UP)) {
        return;
      }
      COLUMN = item_above(ROW, FIRST + 3);
    }
    TRADE->W.COLUMN = COLUMN;
    STATE = 1;
  }
  if (KEYS & PAD_ANY_DOWN) {
    STATE = TRADE->W.COLUMN + 1;
    find_item_below(TRADE->W.ROW, &STATE);
    FIRST = TRADE->W.FIRST_COLUMN;
    if (STATE - FIRST < 0 || STATE - FIRST > 3) {
      if (!(PRESSED & PAD_ANY_DOWN)) {
        return;
      }
      STATE = FIRST;
    }
    TRADE->W.COLUMN = STATE;
    STATE = 1;
  }
  if ((u8)STATE) {
    SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 100);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      CELL = &TRADE_CELLS[(s8)TRADE->W.ROW][TRADE->W.COLUMN];
      if (CELL->REF.ITEM != NULL) {
        HelpGoToItem(&lbl_8033AD68, &CELL->REF, CELL->X, CELL->Y + 40);
      } else {
        HelpClose(&lbl_8033AD68);
      }
    }
  }
}
#pragma pop

#pragma push
static inline void find_items_by_index(TradeProc *TRADE) {
  s32 i;
  s32 j;

  for (i = 0; i < TRADERS; i++) {
    for (j = 0; j < TRADE_SLOTS; j++) {
      if (j < TRADE_WEAPONS && TRADE->W.NO_WEAPONS) {
        TRADE_CELLS[i][j].ACTIVE = 0;
      } else {
        TRADE_CELLS[i][j].ACTIVE = TRADE_CELLS[i][j].REF.ITEM != 0;
      }
    }
  }
}

// the hand goes to the other unit, to its first empty slot for the same kind of item or else to the same place
static inline void go_to_other_unit(TradeProc *TRADE) {
  s32 i;
  s32 FIRST;
  s8 ROW;
  s32 COLUMN;

  TRADE->W.OLD_ROW = TRADE->W.ROW;
  TRADE->W.OLD_COLUMN = TRADE->W.COLUMN;
  TRADE->W.ROW ^= 1;
  TRADE->W.FIRST_COLUMN = TRADE->W.COLUMN & TRADE_WEAPONS;
  ROW = TRADE->W.ROW;
  FIRST = TRADE->W.FIRST_COLUMN;
  if (TRADE_CELLS[ROW][FIRST + 3].ACTIVE == 0) {
    i = FIRST + 3;
    for (;;) {
      if (i < 0 || TRADE_CELLS[ROW][i].ACTIVE != 0) {
        break;
      }
      i--;
    }
    COLUMN = i + 1;
    if (COLUMN - FIRST < 0) {
      COLUMN = FIRST;
    }
    TRADE_CELLS[ROW][COLUMN].ACTIVE = 1;
    TRADE->W.COLUMN = COLUMN;
  }
}

#pragma force_active on
void TradeStartPlacing(TradeProc *TRADE) {
  TRADE->W.FADE = TRADE_SHOWN;
  TRADE->W.PLACING = 1;
  find_items_by_index(TRADE);
  go_to_other_unit(TRADE);
}
#pragma pop

#pragma push
static inline u32 pressed_on(Pad802F9918 *PAD) {
  return PAD->held & (PAD->prev ^ PAD->held);
}

#pragma force_active on
// the player picks the item that changes its place
void TradePickInput(TradeProc *TRADE) {
  u32 PRESSED;

  TradePickMoveHand(TRADE);
  PRESSED = pressed_on(PLAYER_PAD);
  if ((u8)HelpIsOpen(&lbl_8033AD68)) {
    if (PRESSED & (PAD_KEY_B | PAD_KEY_Y)) {
      HelpClose(&lbl_8033AD68);
    }
  } else if (PRESSED & PAD_KEY_A) {
    Cell *CELL = &TRADE_CELLS[TRADE->W.ROW][TRADE->W.COLUMN];
    u8 IS_FANG = 0;
    if (CELL->REF.ITEM != 0) {
      if (*ItemGetFlags(&CELL->REF) & ITEM_FANG) {
        IS_FANG = 1;
      }
    }
    if (IS_FANG) {
      s32 COLUMN = TRADE->W.COLUMN;
      s32 ROW = TRADE->W.ROW;
      HelpOpenNote(TRADE_CELLS[ROW][COLUMN].X, TRADE_CELLS[ROW][COLUMN].Y + 40,
        (*(char *(*)(char *))&(*(char *(*)(char *))&MessageGet))("MW_IPTR"), TRADE);
    } else {
      ProcGoto(PROC_OF(TRADE), TRADE_PLACE);
      SFXPlay("SFX_SYS_SELECT1", 100);
    }
  } else if (PRESSED & PAD_KEY_B) {
    ProcGoto(PROC_OF(TRADE), TRADE_END);
    SFXPlay("SFX_SYS_CANCEL1", 100);
  } else if (PRESSED & PAD_KEY_Y) {
    Cell *CELL = &TRADE_CELLS[TRADE->W.ROW][TRADE->W.COLUMN];
    HelpOpenItem(&lbl_8033AD68, PROC_OF(TRADE), &CELL->REF, CELL->X, CELL->Y + 40);
    lbl_8033AD68.FLAGS |= lbl_803770D4;
  }
}
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord TRADE_SCRIPT[26] = {
  0x00002003, (ProcWord)"E_Trade",
  0x00002005, (ProcWord)&TradeTick,
  0x0000100B,
  // TRADE_PICK
  0x00001001,
  0x0000200F, (ProcWord)&TradeStartPicking,
  0x0000201A, (ProcWord)&TradePickInput,
  // TRADE_WAIT
  0x00031001,
  0x0000100A,
  0x0000100B,
  // TRADE_PLACE
  0x00011001,
  0x0000200F, (ProcWord)&TradeStartPlacing,
  0x0000201A, (ProcWord)&TradePlaceInput,
  0x0000200F, (ProcWord)&TradeSwapStep,
  0x0000100C,
  // TRADE_END
  0x00021001,
  0x0000200F, (ProcWord)&TradeEnd,
  0x0000100B,
  0x00000000
};
PORT_SECTION(".data") ProcWord TRADE_FROM_BASES_SCRIPT[28] = {
  0x00002003, (ProcWord)"E_TradeFromBases",
  0x00002005, (ProcWord)&TradeTick,
  0x00022102, 0x000000C8,
  0x00001104,
  // TRADE_PICK
  0x00001001,
  0x0000200F, (ProcWord)&TradeStartPicking,
  0x0000201A, (ProcWord)&TradePickInput,
  // TRADE_PLACE
  0x00011001,
  0x0000200F, (ProcWord)&TradeStartPlacing,
  0x0000201A, (ProcWord)&TradePlaceInput,
  0x0000200F, (ProcWord)&TradeSwapStep,
  0x0000100C,
  // TRADE_END
  0x00021001,
  0x0000200F, (ProcWord)&TradeEnd,
  0x00032102, 0x000000C8,
  0x00001104,
  0x00000000,
  0x00000000
};
#pragma pop

#pragma push
#pragma opt_common_subs off
static inline s32 find_above(s32 ROW, s32 COLUMN) {
  for (;;) {
    if (COLUMN < 0) break;
    if (TRADE_CELLS[ROW][COLUMN].ACTIVE) break;
    COLUMN--;
  }
  return COLUMN;
}

static inline s32 find_below(s32 ROW, s32 COLUMN) {
  for (;;) {
    if (COLUMN >= TRADE_SLOTS) return -1;
    if (TRADE_CELLS[ROW][COLUMN].ACTIVE) break;
    COLUMN++;
  }
  return COLUMN;
}

static inline void find_nearest(s32 ROW, s32 COLUMN, s32 *FOUND) {
  *FOUND = find_above(ROW, COLUMN);
  if (*FOUND < 0) *FOUND = find_below(ROW, COLUMN);
}

static inline s32 find_first(s32 ROW) {
  s32 COLUMN = 0;
  Cell *CELL = &TRADE_CELLS[ROW][0];
  for (;;) {
    if (COLUMN >= TRADE_SLOTS) return -1;
    if (CELL->ACTIVE) break;
    CELL++;
    COLUMN++;
  }
  return COLUMN;
}

static inline void go_up(s32 ROW, s32 *COLUMN) {
  for (;;) {
    if (*COLUMN < 0) break;
    if (TRADE_CELLS[ROW][*COLUMN].ACTIVE) break;
    (*COLUMN)--;
  }
}

static inline void go_to_last(s32 ROW, s32 *COLUMN) {
  Cell *CELL = &TRADE_CELLS[ROW][TRADE_SLOTS - 1];
  *COLUMN = TRADE_SLOTS - 1;
  for (;;) {
    if (*COLUMN < 0) break;
    if (CELL->ACTIVE) break;
    CELL--;
    (*COLUMN)--;
  }
}

#pragma opt_propagation off
#pragma force_active on
// moves the hand while an item is being picked. it only goes to slots with an item, and round when up or down is pressed again
void TradePickMoveHand(TradeProc *TRADE) {
  u32 HELD;
  u8 MOVED;
  u32 KEYS;
  u32 PRESSED;
  s32 FOUND;
  s32 ROW;
  s32 ABOVE;
  s32 COLUMN;
  Cell *CELL;

  MOVED = 0;
  KEYS = PLAYER_PAD->trig;
  HELD = PLAYER_PAD->held;
  PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);

  if ((KEYS & PAD_ANY_LEFT) && TRADE->W.ROW == 1) {
    find_nearest(0, TRADE->W.COLUMN, &FOUND);
    if (FOUND < 0) return;
    MOVED = 1;
    TRADE->W.ROW = 0;
    TRADE->W.COLUMN = FOUND;
  }
  if ((KEYS & PAD_ANY_RIGHT) && TRADE->W.ROW == 0) {
    find_nearest(1, TRADE->W.COLUMN, &FOUND);
    if (FOUND < 0) return;
    MOVED = 1;
    TRADE->W.ROW = 1;
    TRADE->W.COLUMN = FOUND;
  }
  if (KEYS & PAD_ANY_UP) {
    COLUMN = TRADE->W.COLUMN;
    ROW = TRADE->W.ROW;
    ABOVE = COLUMN - 1;
    go_up(ROW, &ABOVE);
    if (ABOVE < 0) {
      if (!(PRESSED & PAD_ANY_UP)) return;
      go_to_last(ROW, &ABOVE);
    }
    TRADE->W.COLUMN = ABOVE;
    MOVED = 1;
  }
  if (KEYS & PAD_ANY_DOWN) {
    s8 BELOW = TRADE->W.COLUMN;
    ROW = TRADE->W.ROW;
    FOUND = find_below(ROW, BELOW + 1);
    if (FOUND < 0) {
      if (!(PRESSED & PAD_ANY_DOWN)) return;
      FOUND = find_first(ROW);
    }
    TRADE->W.COLUMN = FOUND;
    MOVED = 1;
  }
  if (MOVED) {
    SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 100);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      CELL = &TRADE_CELLS[TRADE->W.ROW][TRADE->W.COLUMN];
      HelpGoToItem(&lbl_8033AD68, &CELL->REF, CELL->X, CELL->Y + 40);
    }
  }
}
#pragma pop

#pragma push
#pragma force_active on
void TradeStartPicking(TradeProc *TRADE) {
  TRADE->W.FADE = TRADE_SHOWN;
  TRADE->W.PLACING = 0;
  find_items(TRADE_CELLS, TRADE);
}

void TradeTick(TradeProc *TRADE) {
  TradeDraw(TRADE);
}
#pragma pop

#pragma push
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_common_subs off

#include "game/menu/trade_cells.h"

extern "C" {
void Gfx2DStateBegin(void);
void Gfx2DStateEnd(void);
void Gfx2DStateTransform(f32 X, f32 Y, f32 Z, f32 SCALE);
void Gfx2DStateAlpha(s32 ALPHA);
void Gfx2DStateMoveDepth(f32 STEP);
void DrawUnitPanel(void *UNIT, s32 X, s32 Y);
void DrawArmyItemsPanel(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, u8 ARMY, u8 ALPHA);
void DrawMovingHand(s32 X, s32 Y, bool MOVING);
void DrawHand(s32 X, s32 Y);
void DrawMenuGlow(s32 X, s32 Y, s32 WIDTH, s32 TINT, u8 ALPHA_FROM, u8 ALPHA_TO, u8 PULSE);
}

// how much further right the second unit is
#define TRADE_COLUMN_WIDTH 280

static inline void set_alpha(f32 ALPHA) {
  Gfx2DStateAlpha((s32)ALPHA);
}

static inline u8 has_item(CellRef *SLOT) {
  return (u8)(((0u - (uptr)SLOT->ITEM) | (uptr)SLOT->ITEM) >> (sizeof(uptr) * 8 - 1));
}

static inline void move_depth(f32 STEP) {
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(STEP);
  Gfx2DStateEnd();
}

static inline void draw_right_side(TradeProc *TRADE, s32 ROW, Unit802BB9C4 **UNITS) {
  Unit802BB9C4 *UNIT;
  CellRef *SLOT;
  s32 i;
  Cell *CELL;
  UNIT = UNITS[ROW];
  DrawUnitPanel(UNIT, 0, 0);
  DrawArmyItemsPanel(0, 100, 264, 272, 0, TRADE->W.PANEL_ALPHA);
  move_depth(-1.0f);
  for (i = 0, CELL = &TRADE_CELLS[ROW][0]; i < TRADE_SLOTS; i++, CELL++) {
    SLOT = &CELL->REF;
    if (has_item(SLOT)) {
      DrawItem(SLOT, UnitCanUseOrConsume(UNIT, SLOT->ITEM), CELL->X - ROW * TRADE_COLUMN_WIDTH, CELL->Y);
    }
  }
}

// one of the two units with its items, which are grey when it can't use them
static inline void draw_side(TradeProc *TRADE, s32 ROW) {
  Cell *CELL;
  CellRef *SLOT;
  s32 i;
  Unit802BB9C4 *UNITS[TRADERS] = {TRADE->W.UNIT, TRADE->W.TARGET};
  if (ROW) {
    draw_right_side(TRADE, ROW, UNITS);
    return;
  }
  DrawUnitPanel(UNITS[ROW], 0, 0);
  DrawArmyItemsPanel(0, 100, 264, 272, 0, TRADE->W.PANEL_ALPHA);
  move_depth(-1.0f);
  for (i = 0, CELL = &TRADE_CELLS[ROW][0]; i < TRADE_SLOTS; i++, CELL++) {
    SLOT = &CELL->REF;
    if (has_item(SLOT)) {
      DrawItem(SLOT, UnitCanUseOrConsume(UNITS[ROW], SLOT->ITEM), CELL->X - ROW * TRADE_COLUMN_WIDTH, CELL->Y);
    }
  }
}

#pragma force_active on
extern "C" void TradeDraw(TradeProc *TRADE) {
  f32 ALPHA;
  s32 TICK;
  s16 X;
  s16 Y;

  TICK = (PROC_OF(TRADE))->TIMER + 1;
  switch (TRADE->W.FADE) {
  case TRADE_SHOWN:
    ALPHA = 1.0f;
    break;
  case TRADE_FADES_IN:
    ALPHA = 0.2f * (5 - TICK);
    break;
  case TRADE_FADES_OUT:
    ALPHA = 0.2f * TICK;
    break;
  default:
    ALPHA = 0.0f;
    break;
  }
  Ease(EASE_OUT_3, 0.0f, 1.0f, ALPHA, 1.0f);
  Gfx2DStateBegin();
  Gfx2DStateTransform(312.0f, 35.0f, 100.0f, 1.0f);
  ALPHA = 255.99f * ALPHA;
  set_alpha(ALPHA);
  Gfx2DStateEnd();
  draw_side(TRADE, 1);
  Gfx2DStateBegin();
  Gfx2DStateTransform(32.0f, 35.0f, 100.0f, 1.0f);
  set_alpha(ALPHA);
  Gfx2DStateEnd();
  draw_side(TRADE, 0);
  Gfx2DStateBegin();
  Gfx2DStateAlpha(255);
  Gfx2DStateEnd();
  if (TRADE->W.FADE == TRADE_SHOWN) {
    // the hand goes half of the way in each tick
    s16 HAND_X;
    move_depth(-1.0f);
    HAND_X = TRADE->W.HAND_X;
    if (HAND_X < 0) {
      TRADE->W.HAND_X = TRADE_CELLS[TRADE->W.ROW][TRADE->W.COLUMN].X;
      TRADE->W.HAND_Y = TRADE_CELLS[TRADE->W.ROW][TRADE->W.COLUMN].Y;
    } else {
      TRADE->W.HAND_X = (HAND_X + TRADE_CELLS[TRADE->W.ROW][TRADE->W.COLUMN].X) / 2;
      TRADE->W.HAND_Y = (TRADE->W.HAND_Y + TRADE_CELLS[TRADE->W.ROW][TRADE->W.COLUMN].Y) / 2;
    }
    X = TRADE_CELLS[TRADE->W.OLD_ROW][TRADE->W.OLD_COLUMN].X;
    Y = TRADE_CELLS[TRADE->W.OLD_ROW][TRADE->W.OLD_COLUMN].Y;
    move_depth(-5.0f);
    DrawMovingHand(TRADE->W.HAND_X, TRADE->W.HAND_Y, !(u8)HelpIsOpen(&lbl_8033AD68));
    move_depth(5.0f);
    // a second hand stays at the picked item
    if (TRADE->W.PLACING == 1) {
      DrawHand(X, Y);
      move_depth(1.0f);
      DrawMenuGlow(X + 116, Y + 13, 237, 24, 25, 75, 0);
      move_depth(-1.0f);
    }
    move_depth(1.0f);
    DrawMenuGlow(TRADE_CELLS[TRADE->W.ROW][TRADE->W.COLUMN].X + 116, TRADE->W.HAND_Y + 13, 237, 24, 25, 75, 1);
    move_depth(-1.0f);
  }
}
#pragma pop
PORT_C_BEGIN

// the constructor and the destructor of the table with the slots, which run before main and after it
#pragma push
#ifdef __MWERKS__
void __construct_array(void *, void *, void *, u32, u32);
void __register_global_object(void *, void *, void *);
#else
static void construct_trade_cell(void *OBJECT) {
  Cell *CELL = (Cell *)OBJECT;
  port_construct_item_slot(&CELL->REF);
}

static void destroy_trade_cell(void *OBJECT) {
  Cell *CELL = (Cell *)OBJECT;
  port_destroy_item_slot(&CELL->REF);
}

void TradeCellsDestroy(void);

static void destroy_trade_cells(void *OBJECT) {
  (void)OBJECT;
  TradeCellsDestroy();
}
#endif

Cell *TradeCellDelete(Cell *CELL, s16 FREE);

#pragma push
#pragma force_active on
void TradeCellsSetUp(void) {
#ifdef __MWERKS__
  extern void TradeCellsDestroy();
  extern s32 TradeCellConstruct(s32 CELL);
  __construct_array(TRADE_CELLS, TradeCellConstruct, TradeCellDelete, sizeof(Cell), TRADERS * TRADE_SLOTS);
  __register_global_object(0, TradeCellsDestroy, &lbl_8031CA88);
#else
  port_rt_construct_array(TRADE_CELLS, construct_trade_cell, destroy_trade_cell,
                          sizeof(Cell), sizeof(TRADE_CELLS) / sizeof(Cell));
  port_rt_register_global_object(NULL, destroy_trade_cells);
#endif
}
#pragma pop

// its .ctors entry belongs to this unit
#pragma force_active on
PORT_CTOR_ENTRY static void *const TradeCellsSetUp__ctor = (void *)TradeCellsSetUp;
#pragma pop

#pragma push
#ifdef __MWERKS__
void __destroy_arr(void *, void (*)(void *, s32), s32, s32);
#endif

#pragma force_active on
void TradeCellsDestroy(void) {
#ifdef __MWERKS__
  __destroy_arr(TRADE_CELLS, (void (*)(void *, s32))TradeCellDelete, sizeof(Cell), TRADERS * TRADE_SLOTS);
#else
  port_rt_destroy_arr(TRADE_CELLS, destroy_trade_cell, sizeof(Cell), sizeof(TRADE_CELLS) / sizeof(Cell));
#endif
}
#pragma pop

#pragma push
#ifdef __MWERKS__
void __dl__FPv(void *OBJECT);
#endif

#pragma force_active on
Cell *TradeCellDelete(Cell *CELL, s16 FREE) {
  if (CELL != NULL) {
    ItemSlotDestroy(&CELL->REF, -1);
    if (FREE > 0) __dl__FPv(CELL);
  }
  return CELL;
}
#pragma pop

#pragma push
#pragma force_active on
#ifdef __MWERKS__
s32 TradeCellConstruct(s32 CELL) {
  ItemSlotConstruct((ItemSlot *)(CELL + 4));
  return CELL;
}
#else
Cell *TradeCellConstruct(Cell *CELL) {
  port_construct_item_slot(&CELL->REF);
  return CELL;
}
#endif
#pragma pop
PORT_C_END
