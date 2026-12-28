#include "m2c/m2c_prelude.h"
#include "game/proto/text_draw.h"
#include "game/native_vtbl.h"
#include "game/port_os_clock.h"
#ifndef __MWERKS__
#include "game/proto/icon_sheet.h"
#endif
#include "game/menu/ref_window_vtbl.h"
#include "game/window_and_item_vtbl.h"
#ifndef __MWERKS__
#include "game/bases/forge_item_window.h"
#include "game/bases/forge_catalog_window.h"
#include "game/bases/bases_work.h"
#include "game/game_new.h"
PORT_C_ENTRY ItemSlot *ItemSlotConstruct(ItemSlot *);
PORT_C_ENTRY ItemSlot *ItemSlotDestroy(ItemSlot *, s16);

ForgeItemWindow::ForgeItemWindow(s32 X, s32 Y, s32 W, s32 H, s32 LAYER)
  : V8029B814(X, Y, W, H, LAYER), MODE(0), EDITING(1),
    ADJUSTMENT{}, UPPER{}, LOWER{}, ITEM{} {
  ItemSlotConstruct(&ITEM);
}

ForgeItemWindow::~ForgeItemWindow() {
  ItemSlotDestroy(&ITEM, -1);
}

s16 ForgeItemWindow::V10_8029B844() const { return 4; }

void ForgeItemWindow::V11_80135A00(s16 X, s16 Y, s16 W, s16 H, u8 PULSES) {
  ForgeStatDrawRowPanel(this, X, Y, W, H, PULSES);
}

void ForgeItemWindow::V12_80135988(BasesListProc *OWNER) {
  ForgeStatDrawFrame(this, OWNER);
}

PORT_C_ENTRY ForgeItemWindow *ForgeStatsNew(s32 X, s32 Y, s32 W, s32 H, s32 LAYER) {
  return new ForgeItemWindow(X, Y, W, H, LAYER);
}

#endif
#include "game/game_new.h"
PORT_C_BEGIN
#include "game/proto/forge_lists.h"
#include "game/proto/text_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/sound_manager.h"
#include "game/proto/text_color_get.h"
#include "game/item/item_slot.h"
#include "game/bases/forge_stats_vtbl.h"
#include "game/bases/text_grid_vtbl.h"
#include "game/map/game_state.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/item/item_ids.h"
#include "game/text/text_colors.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "MH_BSWORD";
  P[8] = "MH_BLANCE";
  P[9] = "MH_BAXE";
  P[10] = "MH_BBOW";
  P[11] = "MH_BMAGIC";
  P[12] = "IID_IRONSWORD";
  P[13] = "MDV_IRN";
  P[14] = "IID_SLIMSWORD";
  P[15] = "MDV_SLM";
  P[16] = "IID_STEELSWORD";
  P[17] = "MDV_STL";
  P[18] = "IID_SILVERSWORD";
  P[19] = "MDV_SLV";
  P[20] = "MDV_HND";
  P[21] = "MDV_FI";
  P[22] = "MDV_TH";
  P[23] = "MDV_WD";
  P[24] = "MDV_LIT";
  P[25] = "IID_IRONLANCE";
  P[26] = "IID_SLIMLANCE";
  P[27] = "IID_STEELLANCE";
  P[28] = "IID_SILVERLANCE";
  P[29] = "IID_HANDSPEAR";
  P[30] = "IID_IRONAXE";
  P[31] = "IID_STEELAXE";
  P[32] = "IID_SILVERAXE";
  P[33] = "IID_HANDAXE";
  P[34] = "IID_IRONBOW";
  P[35] = "IID_STEELBOW";
  P[36] = "IID_SILVERBOW";
  P[37] = "IID_FIRE";
  P[38] = "IID_THUNDER";
  P[39] = "IID_WIND";
  P[40] = "IID_LIGHTNING";
  P[41] = "MH_BATK";
  P[42] = "MH_BHIT";
  P[43] = "MH_BCRIT";
  P[44] = "MH_BWGT";
  P[45] = "MH_IEND";
  P[46] = "SFX_SYS_WPUP_WINDOW_UPDOWN1";
  P[47] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[48] = "MP_ATK";
  P[49] = "MP_HIT";
  P[50] = "MP_CRIT";
  P[51] = "MP_WGT";
  P[52] = "FSHOP_ITEMS_Cxx";
  P[53] = "FSHOP_ITEMS_C%02d";
  P[54] = "MIK_SW";
  P[55] = "MIK_LA";
  P[56] = "MIK_AX";
  P[57] = "MIK_BW";
  P[58] = "MIK_MG";
}
extern void * lbl_8029B74C[];
extern void * lbl_8027FA1C[];
static void tu_pool_lbl_8027FB84(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
}

/* tu file ForgeStatInput */
#pragma push
PORT_C_END
#pragma cplusplus on
#include "game/bases/forge_item_window.h"

// up and down change the stat of a row. the steps of the weight count downwards, a lighter weapon costs more
static inline void change_stat(s8 *STEPS, s16 ROW, u8 CAN_RAISE, u8 CAN_LOWER, u32 PRESSED) {
  if (CAN_RAISE && (PRESSED & PAD_ANY_UP)) {
    if (ROW != FORGE_WEIGHT) {
      (*STEPS)++;
    } else {
      (*STEPS)--;
    }
    SFXPlay("SFX_SYS_WPUP_WINDOW_UPDOWN1", 100);
  } else if (CAN_LOWER && (PRESSED & PAD_ANY_DOWN)) {
    if (ROW != FORGE_WEIGHT) {
      (*STEPS)--;
    } else {
      (*STEPS)++;
    }
    SFXPlay("SFX_SYS_WPUP_WINDOW_UPDOWN1", 100);
  }
}

// attack, hit and weight stay above 0, only the critical rate can go down to it
static inline u8 can_lower_attack(ForgeItemWindow *WINDOW, s8 LEAST, s8 STEPS, s8 MOST) {
  u8 CAN = 0;
  if (LEAST < STEPS && WINDOW->ITEM.ITEM->COMBAT[ITEM_POWER] + STEPS > 1) {
    CAN = 1;
  }
  return CAN;
}

static inline u8 can_lower_hit(ForgeItemWindow *WINDOW, s8 LEAST, s8 STEPS, s8 MOST) {
  u8 CAN = 0;
  if (LEAST < STEPS && WINDOW->ITEM.ITEM->COMBAT[ITEM_HIT] + (s8)(STEPS * FORGE_HIT_STEP) > 1) {
    CAN = 1;
  }
  return CAN;
}

static inline u8 can_lower_critical(ForgeItemWindow *WINDOW, s8 LEAST, s8 STEPS, s8 MOST) {
  u8 CAN = 0;
  if (LEAST < STEPS && WINDOW->ITEM.ITEM->COMBAT[ITEM_CRITICAL] + (s8)(STEPS * FORGE_CRITICAL_STEP) > 0) {
    CAN = 1;
  }
  return CAN;
}

static inline u8 can_lower_weight(ForgeItemWindow *WINDOW, s8 LEAST, s8 STEPS, s8 MOST) {
  u8 CAN = 0;
  if (STEPS < MOST && WINDOW->ITEM.ITEM->COMBAT[ITEM_WEIGHT] - STEPS > 1) {
    CAN = 1;
  }
  return CAN;
}

static inline s16 selected_row(const V8029B814 *WINDOW) { return WINDOW->SELECTED; }

// while an event plays the pad belongs to its script
static inline u8 event_has_input(void) {
  u8 HAS = 0;
  if ((lbl_803753B0 & 0x10) && !(lbl_803753B0 & 0x20)) {
    HAS = 1;
  }
  return HAS;
}

#pragma force_active on
// the input of the forge's stats: the cursor in mode 0, the stat of the cursor's row in mode 1
extern "C" void ForgeStatInput(ForgeItemWindow *WINDOW) {
  s32 ROW;
  u32 PRESSED;
  s8 *STEPS;
  bool CAN_RAISE;
  u8 CAN_LOWER;
  s8 LEAST;
  s8 NOW;
  s8 MOST;

  if (WINDOW->MODE == FORGE_PICKS_ROW) {
    WINDOW->V6();
    return;
  }
  if (WINDOW->MODE != FORGE_CHANGES_STAT) {
    return;
  }
  if (event_has_input()) {
    return;
  }
#ifndef __MWERKS__
  if (WINDOW->ITEM.ITEM == NULL || WINDOW->SELECTED < 0 || WINDOW->SELECTED >= FORGE_END) return;
#endif
  STEPS = 0;
  ROW = WINDOW->SELECTED;
  PRESSED = PLAYER_PAD->trig;
  switch (selected_row(WINDOW)) {
  case FORGE_ATTACK:
    STEPS = &WINDOW->ADJUSTMENT[FORGE_ATTACK];
    LEAST = WINDOW->LOWER[FORGE_ATTACK];
    NOW = *STEPS;
    MOST = WINDOW->UPPER[FORGE_ATTACK];
    CAN_LOWER = can_lower_attack(WINDOW, LEAST, NOW, MOST);
    CAN_RAISE = NOW < MOST;
    break;
  case FORGE_HIT:
    STEPS = &WINDOW->ADJUSTMENT[FORGE_HIT];
    LEAST = WINDOW->LOWER[FORGE_HIT];
    NOW = *STEPS;
    MOST = WINDOW->UPPER[FORGE_HIT];
    CAN_LOWER = can_lower_hit(WINDOW, LEAST, NOW, MOST);
    CAN_RAISE = NOW < MOST;
    break;
  case FORGE_CRITICAL:
    STEPS = &WINDOW->ADJUSTMENT[FORGE_CRITICAL];
    LEAST = WINDOW->LOWER[FORGE_CRITICAL];
    NOW = *STEPS;
    MOST = WINDOW->UPPER[FORGE_CRITICAL];
    CAN_LOWER = can_lower_critical(WINDOW, LEAST, NOW, MOST);
    CAN_RAISE = NOW < MOST;
    break;
  case FORGE_WEIGHT:
    STEPS = &WINDOW->ADJUSTMENT[FORGE_WEIGHT];
    MOST = WINDOW->UPPER[FORGE_WEIGHT];
    NOW = *STEPS;
    LEAST = WINDOW->LOWER[FORGE_WEIGHT];
    CAN_LOWER = can_lower_weight(WINDOW, LEAST, NOW, MOST);
    CAN_RAISE = LEAST < NOW;
    break;
  }
  change_stat(STEPS, selected_row(WINDOW), CAN_RAISE, CAN_LOWER, PRESSED);
}
#ifndef __MWERKS__
void ForgeItemWindow::V7(BasesListProc *) { ForgeStatInput(this); }

CtorSize ForgeItemWindow::V9_80135A54() const {
  if (SELECTED != FORGE_END) {
    return V8029B814::V9_80135A54();
  }
  const s16 OFFSET = (s16)((ROW_HEIGHT - TextLineHeight(-1, 1.0f)) >> 1);
  const CtorSize POSITION = {(s16)(CLIENT_RIGHT - CLIENT_LEFT - 0x50), (s16)(CLIENT_BOTTOM - CLIENT_TOP - 0x10 + OFFSET)};
  return client_position(POSITION);
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file ForgeStatMoveCursor */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma force_active off
extern "C" {
static inline s16 selected_cell(const V8029B814 *WINDOW) { return WINDOW->SELECTED; }
static inline s32 columns_of(const V8029B814 *WINDOW) { return WINDOW->COLUMNS; }
static inline s32 pad_pressed(void) {
  return PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
}
static inline s32 pad_repeated(void) {
  return PLAYER_PAD->trig;
}
static inline u8 event_plays(void) {
  return (lbl_803753B0 & 0x10) && !(lbl_803753B0 & 0x20);
}

#pragma push
#pragma force_active on
// moves the cursor over the four stats and the end row below them. it goes around the sides and from the top row to the bottom
// one, but only with a new press
void ForgeStatMoveCursor(V8029B814 *WINDOW) {
  s16 COLUMNS = columns_of(WINDOW);
  s16 COUNT = WINDOW->V10_8029B844();
  s16 ROWS = (COLUMNS - 1 + COUNT) / COLUMNS;
  s16 ROW = selected_cell(WINDOW) / COLUMNS;
  s16 COLUMN = selected_cell(WINDOW) % COLUMNS;
  if (!event_plays()) {
    s32 REPEATED = pad_repeated();
    s32 PRESSED = pad_pressed();
    s16 BEFORE = WINDOW->SELECTED;
    if (selected_cell(WINDOW) == FORGE_END) {
      if (PRESSED & PAD_ANY_UP) {
        WINDOW->SELECTED = BEFORE - 1;
      } else if (PRESSED & PAD_ANY_LEFT) {
        WINDOW->SELECTED = FORGE_CRITICAL;
      }
    } else {
      if (COLUMNS > 1) {
        s32 IN_ROW = COUNT - ROW * COLUMNS;
        if (IN_ROW > COLUMNS) {
          IN_ROW = COLUMNS;
        }
        if (REPEATED & PAD_ANY_LEFT) {
          if (COLUMN > 0) {
            WINDOW->SELECTED--;
          } else if (REPEATED == PRESSED) {
            WINDOW->SELECTED += IN_ROW - 1;
          }
        } else if (REPEATED & PAD_ANY_RIGHT) {
          if (COLUMN < IN_ROW - 1) {
            WINDOW->SELECTED++;
          } else if (REPEATED == PRESSED) {
            WINDOW->SELECTED -= IN_ROW - 1;
          }
        }
      }
      if (REPEATED & PAD_ANY_UP) {
        if (ROW == 0) {
          if (REPEATED == PRESSED) {
            WINDOW->SELECTED += (ROWS - 1) * COLUMNS;
            if (WINDOW->SELECTED > COUNT - 1) {
              WINDOW->SELECTED = COUNT - 1;
            }
          }
        } else {
          WINDOW->SELECTED -= COLUMNS;
        }
      } else if (REPEATED & PAD_ANY_DOWN) {
        if (ROW == ROWS - 1) {
          WINDOW->SELECTED = FORGE_END;
        } else {
          WINDOW->SELECTED += COLUMNS;
          if (WINDOW->SELECTED > COUNT - 1) {
            WINDOW->SELECTED = COUNT - 1;
          }
        }
      }
    }
    if (BEFORE != WINDOW->SELECTED) {
      SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 100);
    }
  }
}
#pragma pop
}
#ifndef __MWERKS__
void ForgeItemWindow::V6() { ForgeStatMoveCursor(this); }
#endif
#pragma pop
PORT_C_BEGIN

/* tu file ForgeStatDrawCursor */
/* tu file ForgeStatDraw */
/* tu file ForgeStatDrawFrame */
/* tu file ForgeStatDrawRowPanel */
/* tu file ForgeStatCursorPosition */
/* tu file ForgeStatGetHelpText */
/* tu file ForgeStatSetItem */
/* tu file ForgeCatalogDraw */
/* tu file ForgeCatalogSelected */
/* tu file ForgeCatalogCount */
/* tu file ForgeCatalogConstruct */
/* tu file ForgeFamilyDraw */
/* tu file ForgeFamilyGetHelpText */
/* tu file GridInput */
/* tu file GridMoveCursor */
/* tu file GridDrawCursor */
/* tu file GridDrawFrame */
/* tu file GridDrawCellPanel */
/* tu file GridCursorPosition */
/* tu file GridFitHeight */
/* tu file ForgeStatDestroy */
/* tu file ForgeStatCount */
/* tu file __ct__9V8029B814Flllll */
#pragma push
// tu gap rodata
// the numbers of this file, each named by its value
static const u32 lbl_80378940__raw = 0xC0000000;
#define K_MINUS_2 (*(const f32 *)&lbl_80378940__raw)
static const u32 lbl_80378944__raw = 0x3F800000;
#define K_1 (*(const f32 *)&lbl_80378944__raw)
static const u32 lbl_80378948__raw = 0x447A0000;
#define K_1000 (*(const f32 *)&lbl_80378948__raw)
static const u32 lbl_8037894C__raw = 0x40C90FDB;
#define K_2PI (*(const f32 *)&lbl_8037894C__raw)
static const u32 lbl_80378950__raw = 0x40400000;
#define K_3 (*(const f32 *)&lbl_80378950__raw)
static const u32 lbl_80378954__raw = 0x00000000;
#define K_0 (*(const f32 *)&lbl_80378954__raw)
static const u32 lbl_80378968__raw = 0xBF800000;
#define K_MINUS_1 (*(const f32 *)&lbl_80378968__raw)
static const u32 lbl_8037896C__raw = 0xBDCCCCCD;
#define K_MINUS_0_1 (*(const f32 *)&lbl_8037896C__raw)

/* tu file ForgeStatDrawCursor */
#pragma push
PORT_C_END
#pragma cplusplus on
#include "game/proto/Prim2D.h"
#include "game/bases/bases_work.h"
#pragma use_lmw_stmw on
#pragma force_active off

extern "C" {
void DrawMovingHand(s32 X, s32 Y, u8 MOVES);
void ForgeArrowDraw(s32 X, s32 Y, u8 UP, u16 FLAGS);
#ifdef PORT_GAME_SDK
u32 OSGetTick(void);
double cos(double);
#endif
}

#define BUS_CLOCK (GAME_OS_BUS_CLOCK)

static inline u8 takes_input(BasesListProc *OWNER) {
  u8 TAKES = 0;
  if (PROC_OF(OWNER)->HOLD == 0 && PROC_OF(OWNER)->FREEZE == 0) {
    TAKES = 1;
  }
  return TAKES;
}

static inline V8029B814 *top_window(BasesListProc *OWNER) {
  return OWNER->W.LIST.COUNT != 0 ? (V8029B814 *)((LinkPtr *)OWNER->W.LIST.END.PREV)->VAL : 0;
}

// the pad works on this window, the last one of its owner
static inline u8 has_input(BasesListProc *OWNER, V8029B814 *WINDOW) {
  u8 HAS = 0;
  if (takes_input(OWNER) && top_window(OWNER) == WINDOW) {
    HAS = 1;
  }
  return HAS;
}

static inline s16 cell_width(V8029B814 *WINDOW) {
  s16 WIDTH = (s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) / WINDOW->COLUMNS;
  return WIDTH;
}

static inline s32 row_height(const V8029B814 *WINDOW) { return WINDOW->ROW_HEIGHT; }

static inline s16 cell_height(const V8029B814 *WINDOW) { s16 HEIGHT = row_height(WINDOW); return HEIGHT; }

// how far down a line of text starts in a row
static inline s16 text_offset(s16 HEIGHT) {
  return (HEIGHT - TextLineHeight(-1, K_1)) >> 1;
}

#pragma opt_common_subs off
#pragma force_active on
// draws the cursor of the forge's stats. while a stat is changed, arrows above and below it say which way it can still go. they
// swing by three pixels, twice a second
extern "C" void ForgeStatDrawCursor(ForgeItemWindow *WINDOW, BasesListProc *OWNER) {
  s16 WIDTH;
  s16 X;
  s16 Y;
  s16 HEIGHT;
  u8 ACTIVE;
  f32 SWING;
  s16 OFFSET;
  bool CAN_RAISE;
  u8 CAN_LOWER;
  s32 TEXT_Y;
  s16 ARROW_X;
  s16 ARROW_Y;

  WINDOW->V3(OWNER);
  WIDTH = cell_width(WINDOW);
  HEIGHT = cell_height(WINDOW);
  s32 LEFT = WIDTH * (s16)(WINDOW->SELECTED % WINDOW->COLUMNS);
  X = LEFT + WINDOW->MARGIN_X;
  s32 TOP = HEIGHT * (s16)(WINDOW->SELECTED / WINDOW->COLUMNS);
  Y = TOP + WINDOW->MARGIN_Y;
  if (WINDOW->SELECTED == FORGE_END) {
    X = (s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) - 0x50;
    Y = (s16)(WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP) - 0x10;
  }
  // the cursor goes half the way each tick
  s16 CURSOR_X = WINDOW->CURSOR_X;
  if (CURSOR_X < 0 || WINDOW->CURSOR_Y < 0) {
    WINDOW->CURSOR_X = X;
    WINDOW->CURSOR_Y = Y;
  } else {
    WINDOW->CURSOR_X = (CURSOR_X + X + 1) >> 1;
    WINDOW->CURSOR_Y = (WINDOW->CURSOR_Y + Y + 1) >> 1;
  }
  if (!WINDOW->SHOW_CURSOR) {
    return;
  }
  ACTIVE = has_input(OWNER, WINDOW);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_2);
  Gfx2DStateEnd();
  if (WINDOW->MODE == FORGE_PICKS_ROW) {
    DrawMovingHand(WINDOW->CURSOR_X, WINDOW->CURSOR_Y + text_offset(row_height(WINDOW)), ACTIVE);
  } else if (WINDOW->MODE == FORGE_CHANGES_STAT) {
    u32 MS = OSGetTick() / (BUS_CLOCK / 4 / 1000) % 1000;
    f32 SECOND = (f32)MS / K_1000;
    if (ACTIVE) {
      f32 ANGLE = K_2PI * SECOND;
      f64 DISTANCE = __fabs(K_3 * (f32)cos(ANGLE));
      SWING = DISTANCE;
    } else {
      SWING = K_0;
    }
    OFFSET = text_offset(row_height(WINDOW));
#ifndef __MWERKS__
    CAN_RAISE = false;
    CAN_LOWER = 0;
#endif
    switch (WINDOW->SELECTED) {
    case FORGE_ATTACK: {
      s8 STEPS = WINDOW->ADJUSTMENT[FORGE_ATTACK];
      s8 LEAST = WINDOW->LOWER[FORGE_ATTACK];
      s8 MOST = WINDOW->UPPER[FORGE_ATTACK];
      CAN_LOWER = can_lower_attack(WINDOW, LEAST, STEPS, MOST);
      CAN_RAISE = STEPS < MOST;
      break;
    }
    case FORGE_HIT: {
      s8 STEPS = WINDOW->ADJUSTMENT[FORGE_HIT];
      s8 LEAST = WINDOW->LOWER[FORGE_HIT];
      s8 MOST = WINDOW->UPPER[FORGE_HIT];
      CAN_LOWER = can_lower_hit(WINDOW, LEAST, STEPS, MOST);
      CAN_RAISE = STEPS < MOST;
      break;
    }
    case FORGE_CRITICAL: {
      s8 STEPS = WINDOW->ADJUSTMENT[FORGE_CRITICAL];
      s8 LEAST = WINDOW->LOWER[FORGE_CRITICAL];
      s8 MOST = WINDOW->UPPER[FORGE_CRITICAL];
      CAN_LOWER = can_lower_critical(WINDOW, LEAST, STEPS, MOST);
      CAN_RAISE = STEPS < MOST;
      break;
    }
    case FORGE_WEIGHT: {
      s8 STEPS = WINDOW->ADJUSTMENT[FORGE_WEIGHT];
      s8 MOST = WINDOW->UPPER[FORGE_WEIGHT];
      s8 LEAST = WINDOW->LOWER[FORGE_WEIGHT];
      CAN_LOWER = can_lower_weight(WINDOW, LEAST, STEPS, MOST);
      CAN_RAISE = LEAST < STEPS;
      break;
    }
    }
    ARROW_X = X + (WIDTH - 0xF - WINDOW->MARGIN_X * 2);
    TEXT_Y = Y + OFFSET;
    ARROW_Y = TEXT_Y - 0x17;
    if (CAN_RAISE) {
      ForgeArrowDraw(ARROW_X, (f32)ARROW_Y - SWING, 1, 0x10);
    }
    {
      s16 BELOW = TEXT_Y + TextLineHeight(-1, K_1);
      if (CAN_LOWER) {
        ForgeArrowDraw(ARROW_X, (f32)BELOW + SWING, 0, 0x10);
      }
    }
  }
  if (WINDOW->SELECTED != FORGE_END) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_3);
    Gfx2DStateEnd();
    WINDOW->V11_80135A00(X - WINDOW->MARGIN_X, Y, WIDTH, HEIGHT, ACTIVE);
  }
}
#ifndef __MWERKS__
void ForgeItemWindow::V5(BasesListProc *OWNER) { ForgeStatDrawCursor(this, OWNER); }
#endif
#pragma pop
PORT_C_BEGIN

/* tu file ForgeStatDraw */
#pragma push
PORT_C_END
#pragma cplusplus on
#include "game/proto/item.h"
#include "game/proto/item_functions.h"
#include "game/proto/system_functions.h"
#pragma use_lmw_stmw on
#pragma force_active off
#include "game/gxcolor.h"

extern "C" {
static inline s16 row_height16(const V8029B814 *WINDOW) { return WINDOW->ROW_HEIGHT; }
static inline s16 margin_x(const V8029B814 *WINDOW) { return WINDOW->MARGIN_X; }
static inline s8 attack_steps(const ForgeItemWindow *WINDOW) { return WINDOW->ADJUSTMENT[FORGE_ATTACK]; }
static inline u8 hit_steps(const ForgeItemWindow *WINDOW) { return WINDOW->ADJUSTMENT[FORGE_HIT]; }
static inline u8 critical_steps(const ForgeItemWindow *WINDOW) { return WINDOW->ADJUSTMENT[FORGE_CRITICAL]; }

static inline s32 text_top(s16 TOP, s16 HEIGHT) {
  return TOP + ((HEIGHT - TextLineHeight(-1, K_1)) >> 1);
}

static inline void draw_label(s16 X, s16 Y, char *MESSAGE) {
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, Y);
  Gfx2DSetColor(0xFF, 0x80, 0, 0xFF);
  Gfx2DSetText(MessageGet(MESSAGE));
  Gfx2DEndDraw();
}
}

// a number that isn't the weapon's own is yellow
#define SET_NUMBER_COLOR(CHANGED)              \
  if (CHANGED) {                    \
    Gfx2DSetGXColor(*TextColorGet(TEXT_YELLOW)); \
  } else {                       \
    Gfx2DSetGXColor(*TextColorGet(TEXT_WHITE)); \
  }

#pragma opt_common_subs off
#pragma force_active on
extern "C" {
// draws the four stats of the forge, each with the steps taken so far
void ForgeStatDraw(ForgeItemWindow *WINDOW, BasesListProc *OWNER) {
  s32 HEIGHT;
  s32 LEFT;
  s32 WIDTH;
  s16 FIRST_Y;
  s16 SECOND_Y;
  s32 ATTACK;
  s32 NUMBER_X;
  s32 WEIGHT_X;
  s32 HIT_X;
  s32 SECOND_ROW;
  s16 MARGINS;
  s32 HIT;
  s32 CRITICAL;
  s32 WEIGHT;

  WINDOW->V12_80135988(OWNER);
  WINDOW->V3(OWNER);
  WIDTH = (s16)((s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) / WINDOW->COLUMNS);
  HEIGHT = row_height16(WINDOW);
  LEFT = margin_x(WINDOW);
  FIRST_Y = (s16)text_top(WINDOW->MARGIN_Y, HEIGHT);
  MARGINS = (s16)(WINDOW->MARGIN_X * 2);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();

  draw_label(LEFT, FIRST_Y, "MP_ATK");
  Gfx2DBeginDraw(6);
  ATTACK = (u8)ItemSlotGetMight(&WINDOW->ITEM) + attack_steps(WINDOW);
  if (ATTACK < 1) {
    ATTACK = 1;
  }
  SET_NUMBER_COLOR(WINDOW->ADJUSTMENT[FORGE_ATTACK] != 0 || (s8)ItemGetForgeMight(&WINDOW->ITEM))
  NUMBER_X = (s16)LEFT + WIDTH - MARGINS;
  Gfx2DSetNumber(NUMBER_X, FIRST_Y, 0, 0, ATTACK);
  Gfx2DEndDraw();

  HIT_X = LEFT + WIDTH;
  draw_label(HIT_X, FIRST_Y, "MP_HIT");
  Gfx2DBeginDraw(6);
  HIT = ItemSlotGetHit(&WINDOW->ITEM) + (s8)(hit_steps(WINDOW) * FORGE_HIT_STEP);
  if (HIT < 1) {
    HIT = 1;
  }
  SET_NUMBER_COLOR(WINDOW->ADJUSTMENT[FORGE_HIT] != 0 || (s8)ItemGetForgeHit(&WINDOW->ITEM))
  Gfx2DSetNumber((s16)HIT_X + WIDTH - MARGINS, FIRST_Y, 0, 0, HIT);
  Gfx2DEndDraw();

  SECOND_ROW = FIRST_Y + HEIGHT;
  draw_label(LEFT, SECOND_ROW, "MP_CRIT");
  Gfx2DBeginDraw(6);
  CRITICAL = ItemSlotGetCritical(&WINDOW->ITEM) + (s8)(critical_steps(WINDOW) * FORGE_CRITICAL_STEP);
  if (CRITICAL < 0) {
    CRITICAL = 0;
  }
  SET_NUMBER_COLOR(WINDOW->ADJUSTMENT[FORGE_CRITICAL] != 0 || (s8)ItemGetForgeCritical(&WINDOW->ITEM))
  SECOND_Y = (s16)SECOND_ROW;
  Gfx2DSetNumber(NUMBER_X, SECOND_Y, 0, 0, CRITICAL);
  Gfx2DEndDraw();

  WEIGHT_X = LEFT + WIDTH;
  draw_label(WEIGHT_X, SECOND_ROW, "MP_WGT");
  Gfx2DBeginDraw(6);
  WEIGHT = ItemSlotGetWeight(&WINDOW->ITEM) - WINDOW->ADJUSTMENT[FORGE_WEIGHT];
  if (WEIGHT < 1) {
    WEIGHT = 1;
  }
  SET_NUMBER_COLOR(WINDOW->ADJUSTMENT[FORGE_WEIGHT] != 0 || (s8)ItemGetForgeWeight(&WINDOW->ITEM))
  Gfx2DSetNumber((s16)WEIGHT_X + WIDTH - MARGINS, SECOND_Y, 0, 0, WEIGHT);
  Gfx2DEndDraw();
}
#pragma force_active off
}
#ifndef __MWERKS__
void ForgeItemWindow::V4(BasesListProc *OWNER) { ForgeStatDraw(this, OWNER); }
#endif
#pragma pop
PORT_C_BEGIN

/* tu file ForgeStatDrawFrame */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
void ModelFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS);
void LineDraw(s16 X0, s16 Y0, s16 X1, s16 Y1, s32 FLAGS, GXColor *COLOR);
void EndButtonDraw(s32 X, s32 Y, s32 FLAGS);
}

static inline s32 content_x(const V8029B814 *WINDOW) { return WINDOW->MARGIN_X + WINDOW->CLIENT_LEFT; }
static inline s32 content_y(const V8029B814 *WINDOW) { return WINDOW->MARGIN_Y + WINDOW->CLIENT_TOP; }

#pragma opt_propagation off
#pragma force_active on
// draws the frame of the forge's stats, a line under each and the prompt of the end row
extern "C" void ForgeStatDrawFrame(ForgeItemWindow *WINDOW, BasesListProc *OWNER) {
  s16 CELL_WIDTH;
  s16 CELL_HEIGHT;
  s16 WIDTH;
  s16 HEIGHT;
  s32 CELL_X;
  s32 CELL_Y;
  s16 i;
  s16 j;
  s16 X;
  s16 Y;
  s32 OFFSET;
  GXColor COLOR;

  WINDOW->V2(OWNER);
  WIDTH = WINDOW->RIGHT - WINDOW->LEFT;
  HEIGHT = WINDOW->BOTTOM - WINDOW->TOP;
  if (WINDOW->SHOW_FRAME) {
    ModelFrameDraw(0, 0, WIDTH, HEIGHT, 0xB3, 0x10);
  }
  CELL_HEIGHT = WINDOW->ROW_HEIGHT;
  CELL_WIDTH = (s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) / WINDOW->COLUMNS;
  for (i = 0, CELL_Y = 0; i < (s16)(((s16)(WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP) - WINDOW->MARGIN_Y * 2) / WINDOW->ROW_HEIGHT); i++) {
    for (j = 0, CELL_X = 0; j < WINDOW->COLUMNS; j++) {
      X = CELL_X + content_x(WINDOW);
      Y = CELL_Y + content_y(WINDOW);
      OFFSET = (CELL_HEIGHT - TextLineHeight(-1, K_1)) >> 1;
      s32 FONT_HEIGHT = TextLineHeight(-1, K_1);
      s16 TEXT_HEIGHT = FONT_HEIGHT + OFFSET;
      s16 LINE_WIDTH = CELL_WIDTH - WINDOW->MARGIN_X * 2;
      COLOR.r = 0xFF;
      COLOR.g = 0xFF;
      COLOR.b = 0xFF;
      COLOR.a = 0x4C;
      LineDraw(X, (s16)(Y + TEXT_HEIGHT), (s16)(X + LINE_WIDTH), (s16)(Y + TEXT_HEIGHT), 0x10, &COLOR);
      CELL_X += CELL_WIDTH;
    }
    CELL_Y += CELL_HEIGHT;
  }
  if (WINDOW->EDITING) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_MINUS_0_1);
    Gfx2DStateEnd();
    EndButtonDraw((s16)(WIDTH - 0x5C), (s16)(HEIGHT - 0x10), 0x10);
  }
}
#pragma pop
PORT_C_BEGIN

/* tu file ForgeStatDrawRowPanel */
#pragma push
void DrawMenuGlow(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LOW_ALPHA, s32 HIGH_ALPHA, s32 PULSES);

#pragma force_active on
// the panel behind the stat the cursor is on
void ForgeStatDrawRowPanel(void *WINDOW, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s32 PULSES) {
  DrawMenuGlow(X + (WIDTH >> 1), Y + (HEIGHT >> 1), WIDTH, 0x18, 0x19, 0x4C, PULSES);
}
#pragma pop

/* tu file ForgeStatCursorPosition */
#pragma push
// the members are read through inlines because that fixes the registers
#pragma use_lmw_stmw on
PORT_C_END
#pragma cplusplus on
#include "game/menu/ui_constructors.h"
#include "game/bases/item_grid_window.h"
#include "game/menu/window_record_view.h"

#ifdef __MWERKS__
static inline s16 divide(s16 A, s16 B) { return A / B; }
static inline s16 grid_height(const V8029B814 *WINDOW) { return WINDOW->ROW_HEIGHT; }
static inline s16 grid_columns(const V8029B814 *WINDOW) { return WINDOW->COLUMNS; }
static inline s16 grid_cell(const V8029B814 *WINDOW) { return WINDOW->SELECTED; }
#endif
#pragma force_active on
// where the help window points to on the screen, the text of the row the cursor is on
#ifdef __MWERKS__
extern "C" void ForgeStatCursorPosition(Pos__10 *OUT, const V8029B814 *WINDOW) {
  s16 COLUMNS;
  s32 HEIGHT;
  s16 X;
  s16 Y;
  s16 OFFSET;
  Pt8014071C ON_SCREEN;
  Pt8014071C POINT;

  COLUMNS = grid_columns(WINDOW);
  X = divide((s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT), COLUMNS) * (s16)(grid_cell(WINDOW) % COLUMNS) - -WINDOW->MARGIN_X;
  Y = (HEIGHT = grid_height(WINDOW)) * (s16)(grid_cell(WINDOW) / COLUMNS) - -(s32)WINDOW->MARGIN_Y;
  OFFSET = ((s16)HEIGHT - TextLineHeight(-1, K_1)) >> 1;
  if (WINDOW->SELECTED == FORGE_END) {
    X = (s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) - 0x50;
    Y = (s16)(WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP) - 0x10;
  }
  POINT.X = X;
  POINT.Y = Y + OFFSET;
  *OUT = *WindowToScreen(window_record(WINDOW), &ON_SCREEN, &POINT);
}
#else
extern "C" void ForgeStatCursorPosition(Pos__10 *OUT, const V8029B814 *WINDOW) {
  const CtorSize POSITION = WINDOW->V9_80135A54();
  *OUT = Pos__10(POSITION.x, POSITION.y);
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file ForgeStatGetHelpText */
#pragma push
PORT_C_END
#pragma cplusplus on
extern "C" void * lbl_8029B74C[];

#pragma force_active on
// the help text of a row
extern "C" s32 ForgeStatGetHelpText(const V8029B814 *WINDOW) {
  return (*(s32 (*)[])&(*(s32 (*)[])&lbl_8029B74C))[WINDOW->SELECTED];
}
#ifndef __MWERKS__
const char *ForgeItemWindow::help() const {
  return FORGE_ATTACK <= SELECTED && SELECTED <= FORGE_END ? (const char *)lbl_8029B74C[SELECTED] : "";
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file ForgeStatSetItem */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// takes the weapon to forge, with the steps it has already
extern "C" void ForgeStatSetItem(ForgeItemWindow *WINDOW, ItemSlot *ITEM) {
  ItemAssign(&WINDOW->ITEM, ITEM);
  WINDOW->ADJUSTMENT[FORGE_WEIGHT] = 0;
  WINDOW->ADJUSTMENT[FORGE_CRITICAL] = 0;
  WINDOW->ADJUSTMENT[FORGE_HIT] = 0;
  WINDOW->ADJUSTMENT[FORGE_ATTACK] = 0;
  WINDOW->ADJUSTMENT[FORGE_ATTACK] = ItemGetForgeMight(ITEM);
  WINDOW->ADJUSTMENT[FORGE_HIT] = ItemGetForgeHit(ITEM);
  WINDOW->ADJUSTMENT[FORGE_CRITICAL] = ItemGetForgeCritical(ITEM);
#ifdef __MWERKS__
  WINDOW->ADJUSTMENT[FORGE_WEIGHT] = (*(s8 (*)(ItemSlot *))&(*(s8 (*)(ItemSlot *))&ItemGetForgeWeight))(ITEM);
#else
  WINDOW->ADJUSTMENT[FORGE_WEIGHT] = (s8)ItemGetForgeWeight(ITEM);
#endif
  WINDOW->UPPER[FORGE_ATTACK] = 5;
  WINDOW->LOWER[FORGE_ATTACK] = -5;
  WINDOW->UPPER[FORGE_HIT] = 5;
  WINDOW->LOWER[FORGE_HIT] = -5;
  WINDOW->UPPER[FORGE_CRITICAL] = 3;
  WINDOW->LOWER[FORGE_CRITICAL] = -3;
  WINDOW->UPPER[FORGE_WEIGHT] = 5;
  WINDOW->LOWER[FORGE_WEIGHT] = -5;
}
#pragma pop
PORT_C_BEGIN

/* tu file ForgeCatalogDraw */
#pragma push
// matching note: one local LEFT that holds the page count first, plus narrowing copies CELL_X/CELL_Y
// it changes no behaviour, plainer code compiles to different instructions
// LEFT is reused after the page count, so the second web is a backend temp whose load copy coalesces and keeps WINDOW in r31
PORT_C_END
#pragma cplusplus on
#pragma force_active off
#pragma use_lmw_stmw on
#include "game/bases/forge_catalog_window.h"

extern "C" {
#ifdef __MWERKS__
void IconSheetDraw(void *SHEET, s16 X, s16 Y, s32 ICON);
#include "game/gfx/icon_sheet_class.h"
#endif

static inline s16 height_of_row(const V8029B814 *WINDOW) { return WINDOW->ROW_HEIGHT; }
static inline s16 left_margin(const V8029B814 *WINDOW) { return WINDOW->MARGIN_X; }
static inline s16 column_count(const V8029B814 *WINDOW) { return WINDOW->COLUMNS; }
}

#pragma force_active on
extern "C" {
#ifdef __MWERKS__
// draws the weapons of a family that the chapter's list has, two in a row
void ForgeCatalogDraw(ForgeCatalogWindow *WINDOW, BasesListProc *OWNER) {
  s16 CELL_X;
  s16 OFFSET;
  ForgeWare *WARE;
  s16 CELL_Y;
  ForgeWare *NEXT;
  s32 FONT_HEIGHT;
  s32 LEFT;
  s16 TOP;
  s32 COLUMNS;
  ItemRec *ITEM;
  s32 TEXT_Y;
  s16 LINE;
  s32 X;
  s32 WIDTH;
  s32 HEIGHT;
  s16 ROWS;
  s32 Y;
  s16 COUNT;
  s16 i;
  s16 j;

  WINDOW->V12_80135988(OWNER);
  WINDOW->V3(OWNER);
  COLUMNS = column_count(WINDOW);
  LEFT = WINDOW->V10_8029B844();
  ROWS = (COLUMNS - 1 + LEFT) / COLUMNS;
  WIDTH = cell_width(WINDOW);
  HEIGHT = height_of_row(WINDOW);
  LEFT = left_margin(WINDOW);
  TOP = WINDOW->MARGIN_Y;
  FONT_HEIGHT = TextLineHeight(-1, K_1);
  LINE = HEIGHT;
  TOP = TOP + ((LINE - FONT_HEIGHT) >> 1);
  OFFSET = (0x18 - TextLineHeight(-1, K_1)) >> 1;
  Y = TOP;
  WINDOW->V10_8029B844();
  COUNT = 0;
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateEnd();
  NEXT = WINDOW->WARES[WINDOW->FAMILY];
  TEXT_Y = TOP + OFFSET;
  for (i = 0; i < ROWS; i++) {
    CELL_Y = Y;
    X = LEFT;
    WARE = NEXT;
    for (j = 0; j < (s16)COLUMNS;) {
      if (COUNT >= FORGE_WARES) {
        goto end;
      }
      if (WARE->ITEM != NULL) {
        ITEM = static_cast<ItemRec *>(ItemGetByIID(WARE->ITEM));
        IconSheetDraw(lbl_802FA7E8, CELL_X = X, CELL_Y, ITEM->ICON + 0x61);
        Gfx2DStateBegin();
        Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 0x13);
        Gfx2DStateEnd();
        TextQueueStyled(CELL_X + 0x18, TEXT_Y, 0xE, 1, 0, MessageGet(WARE->LABEL), K_1, K_0);
        X += WIDTH;
        j++;
      }
      WARE++;
      NEXT++;
      COUNT++;
    }
    TEXT_Y += LINE;
    Y += HEIGHT;
  }
end:
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#else
void ForgeCatalogDraw(ForgeCatalogWindow *WINDOW, BasesListProc *OWNER) { WINDOW->V4(OWNER); }
#endif
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ForgeCatalogSelected */
#pragma push
// the declaration order WARE, COUNT, i, SELECTED fixes the registers
PORT_C_END
#pragma cplusplus on

#pragma force_active on
#ifdef __MWERKS__
// the weapon the cursor is on, counted without the gaps in the list
extern "C" void *ForgeCatalogSelected(const ForgeCatalogWindow *WINDOW) {
  const ForgeWare *WARE;
  s16 COUNT;
  s32 i;
  s16 SELECTED;
  COUNT = 0;
  WARE = WINDOW->WARES[WINDOW->FAMILY];
  SELECTED = selected_cell(WINDOW);
  for (i = 0; i < FORGE_WARES; i++, WARE++) {
    if (WARE->ITEM != NULL) {
      if (COUNT++ == SELECTED) {
        break;
      }
    }
  }
  return ItemGetByIID(WARE->ITEM);
}
#else
extern "C" void *ForgeCatalogSelected(const ForgeCatalogWindow *WINDOW) { return (void *)WINDOW->selected(); }
#endif
#pragma pop
PORT_C_BEGIN

/* tu file ForgeCatalogCount */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma force_active on
#ifdef __MWERKS__
// how many weapons of the family there are
extern "C" s16 ForgeCatalogCount(const ForgeCatalogWindow *WINDOW) {
  ForgeWare *WARES = WINDOW->WARES[WINDOW->FAMILY];
  s16 COUNT = 0;
  if (WARES[0].ITEM) COUNT++;
  if (WARES[1].ITEM) COUNT++;
  if (WARES[2].ITEM) COUNT++;
  if (WARES[3].ITEM) COUNT++;
  if (WARES[4].ITEM) COUNT++;
  if (WARES[5].ITEM) COUNT++;
  if (WARES[6].ITEM) COUNT++;
  if (WARES[7].ITEM) COUNT++;
  if (WARES[8].ITEM) COUNT++;
  return COUNT;
}
#else
extern "C" s16 ForgeCatalogCount(const ForgeCatalogWindow *WINDOW) { return WINDOW->V10_8029B844(); }
#endif
#pragma pop
PORT_C_BEGIN

/* tu file ForgeCatalogConstruct */
#pragma push
#ifdef PORT_GAME_SDK
s32 sprintf(char *, const char *, ...);
#endif

#pragma force_active on
#ifdef __MWERKS__
// the window as its constructor sees it
typedef struct NewCatalog {
  void *TABLE;
  u8 PAD4[0x48];
  s32 FAMILY;
  char *WARES;
} NewCatalog;

// the constructor of the window with the weapons of a family. what is on sale depends on the chapter
NewCatalog *ForgeCatalogConstruct(NewCatalog *WINDOW, s32 FAMILY, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER) {
  extern void *__ct__9V8029B814Flllll();
  char *KEY;
  (*(void *(*)(void *, s32, s32, s32, s32, s32))&(*(void *(*)(void *, s32, s32, s32, s32, s32))&__ct__9V8029B814Flllll))(WINDOW, X, Y, WIDTH, HEIGHT, LAYER);
  WINDOW->TABLE = lbl_8029B79C;
  WINDOW->FAMILY = FAMILY;
  KEY = "FSHOP_ITEMS_Cxx";
  sprintf(KEY, "FSHOP_ITEMS_C%02d", lbl_8033A708.CHAPTER);
  WINDOW->WARES = (char *)IdentFind(KEY);
  if (WINDOW->WARES == NULL) {
    WINDOW->WARES = (*(char (*)[])&(*(char (*)[])&lbl_8027FA1C));
  }
  return WINDOW;
}
#endif
#pragma pop

/* tu file ForgeFamilyDraw */
#pragma push
// opt_lifetimes off lets the loop reuse WIDTH and Y
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on

typedef struct {
  s16 X;
  s16 Y;
  s16 ICON;
  s16 PAD6;
  char *LABEL;
} FamilyCell;
typedef struct {
  FamilyCell CELLS[5];
} FamilyCells;

extern "C" {
extern FamilyCells lbl_8027F9E0;
}

#pragma opt_lifetimes off
#pragma force_active on
// draws the five weapon families: swords, lances, axes, bows and magic
extern "C" void ForgeFamilyDraw(V8029B814 *WINDOW, BasesListProc *OWNER) {
  s16 HEIGHT;
  s16 X;
  s16 WIDTH;
  s16 Y;
  s16 OFFSET;
  FamilyCells FAMILIES;
  FamilyCell *CELL;
  s32 i;

  WINDOW->V12_80135988(OWNER);
  WINDOW->V3(OWNER);
  WIDTH = (s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) / WINDOW->COLUMNS;
  HEIGHT = WINDOW->ROW_HEIGHT + 0;
  X = WINDOW->MARGIN_X + 0;
  Y = WINDOW->MARGIN_Y + ((HEIGHT - 0x18) >> 1);
  OFFSET = (0x18 - TextLineHeight(-1, K_1)) >> 1;
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateEnd();
  FAMILIES = lbl_8027F9E0;
  FAMILIES.CELLS[0].X = X;
  FAMILIES.CELLS[0].Y = Y;
  FAMILIES.CELLS[0].LABEL = MessageGet("MIK_SW");
  FAMILIES.CELLS[1].X = X + WIDTH;
  FAMILIES.CELLS[1].Y = Y;
  FAMILIES.CELLS[1].LABEL = MessageGet("MIK_LA");
  FAMILIES.CELLS[2].X = X;
  FAMILIES.CELLS[2].Y = Y + HEIGHT;
  FAMILIES.CELLS[2].LABEL = MessageGet("MIK_AX");
  FAMILIES.CELLS[3].X = X + WIDTH;
  FAMILIES.CELLS[3].Y = Y + HEIGHT;
  FAMILIES.CELLS[3].LABEL = MessageGet("MIK_BW");
  FAMILIES.CELLS[4].X = X;
  FAMILIES.CELLS[4].Y = Y + HEIGHT + HEIGHT;
  FAMILIES.CELLS[4].LABEL = MessageGet("MIK_MG");
  for (i = 0, CELL = FAMILIES.CELLS; i < 5; i++, CELL++) {
    WIDTH = CELL->X;
    Y = CELL->Y;
    IconSheetDraw(lbl_802FA7E8, WIDTH, Y, CELL->ICON);
    Gfx2DStateBegin();
    Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 0x13);
    Gfx2DStateEnd();
#ifdef __MWERKS__
    (*(void (*)(s16 X, s16 Y, s32 COLOR, u8 SHADOW, u8 OUTLINE, f32 SCALE, f32 SPACING, char *FORMAT, ...))&(*(void (*)(s16 X, s16 Y, s32 COLOR, u8 SHADOW, u8 OUTLINE, f32 SCALE, f32 SPACING, char *FORMAT, ...))&TextQueueStyled))(WIDTH + 0x18, Y + OFFSET, TEXT_WHITE, 1, 0, K_1, K_0, CELL->LABEL);
#else
    TextQueueStyled(WIDTH + 0x18, Y + OFFSET, TEXT_WHITE, 1, 0, CELL->LABEL, K_1, K_0);
#endif
  }
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#pragma pop
PORT_C_BEGIN

/* tu file ForgeFamilyGetHelpText */
#pragma push
#include "game/bases/forge_list_table.h"

#pragma force_active on
#pragma cplusplus on
#include "game/bases/item_grid_window.h"
// the help text of a family
extern "C" s32 ForgeFamilyGetHelpText(V8029B814 *WINDOW) {
  return (*(s32 (*)[])&(*(s32 (*)[])&lbl_8029B738))[WINDOW->SELECTED];
}
#pragma cplusplus reset
#pragma pop

/* tu file GridInput */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
extern "C" {
// the input of a grid is its cursor movement
void GridInput(V8029B814 *WINDOW) {
  WINDOW->V6();
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file GridMoveCursor */
#pragma push
// the cell is read through an inline and BEFORE reads the member directly, so mwcc keeps the separate loads of the
// original
PORT_C_END
#pragma cplusplus on
#pragma force_active off
extern "C" {
static inline s16 cell_of(const V8029B814 *WINDOW) { return WINDOW->SELECTED; }
static inline void step(V8029B814 *WINDOW, s16 COLUMNS, s16 COUNT, s16 ROW, s16 ROWS, s16 COLUMN) {
  s32 PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  s32 REPEATED = PLAYER_PAD->trig;
  if (COLUMNS > 1) {
    s32 IN_ROW = COUNT - ROW * COLUMNS;
    if (IN_ROW > COLUMNS) {
      IN_ROW = COLUMNS;
    }
    if (REPEATED & PAD_ANY_LEFT) {
      if (COLUMN > 0) {
        WINDOW->SELECTED--;
      } else if (REPEATED == PRESSED) {
        WINDOW->SELECTED += IN_ROW - 1;
      }
    } else if (REPEATED & PAD_ANY_RIGHT) {
      if (COLUMN < IN_ROW - 1) {
        WINDOW->SELECTED++;
      } else if (REPEATED == PRESSED) {
        WINDOW->SELECTED -= IN_ROW - 1;
      }
    }
  }
  if (REPEATED & PAD_ANY_UP) {
    if (ROW == 0) {
      if (REPEATED == PRESSED) {
        WINDOW->SELECTED += (ROWS - 1) * COLUMNS;
        if (WINDOW->SELECTED > COUNT - 1) {
          WINDOW->SELECTED = COUNT - 1;
        }
      }
    } else {
      WINDOW->SELECTED -= COLUMNS;
    }
  } else if (REPEATED & PAD_ANY_DOWN) {
    if (ROW == ROWS - 1) {
      if (REPEATED == PRESSED) {
        WINDOW->SELECTED -= (ROWS - 1) * COLUMNS;
      }
    } else {
      WINDOW->SELECTED += COLUMNS;
      if (WINDOW->SELECTED > COUNT - 1) {
        WINDOW->SELECTED = COUNT - 1;
      }
    }
  }
}
}

#pragma force_active on
extern "C" {
// moves the cursor over a grid. it goes around at every edge, but only with a new press
void GridMoveCursor(V8029B814 *WINDOW) {
  s16 COLUMNS = columns_of(WINDOW);
  s16 COUNT = WINDOW->V10_8029B844();
  s16 ROWS = (COLUMNS - 1 + COUNT) / COLUMNS;
  s16 ROW = cell_of(WINDOW) / COLUMNS;
  s16 COLUMN = cell_of(WINDOW) % COLUMNS;
  if (!event_plays()) {
    s16 BEFORE = WINDOW->SELECTED;
    step(WINDOW, COLUMNS, COUNT, ROW, ROWS, COLUMN);
    if (BEFORE != WINDOW->SELECTED) {
      SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 0x64);
    }
  }
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file GridDrawCursor */
#pragma push
// the whole body is an inline, as in RosterOutfitDrawCursor
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on

static inline void move_and_draw(V8029B814 *WINDOW, BasesListProc *OWNER, s16 WIDTH, s16 X, s16 &Y) {
  s16 HEIGHT;
  u8 ACTIVE;
  HEIGHT = row_height(WINDOW);
  s32 TOP = HEIGHT * (s16)(WINDOW->SELECTED / WINDOW->COLUMNS);
  Y = TOP + WINDOW->MARGIN_Y;
  s16 CURSOR_X = WINDOW->CURSOR_X;
  if (CURSOR_X < 0 || WINDOW->CURSOR_Y < 0) {
    WINDOW->CURSOR_X = X;
    WINDOW->CURSOR_Y = Y;
  } else {
    WINDOW->CURSOR_X = (CURSOR_X + X + 1) >> 1;
    WINDOW->CURSOR_Y = (WINDOW->CURSOR_Y + Y + 1) >> 1;
  }
  if (WINDOW->SHOW_CURSOR != 0) {
    ACTIVE = has_input(OWNER, WINDOW);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_MINUS_2);
    Gfx2DStateEnd();
    DrawMovingHand(WINDOW->CURSOR_X, WINDOW->CURSOR_Y + text_offset(row_height(WINDOW)), ACTIVE);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_3);
    Gfx2DStateEnd();
    WINDOW->V11_80135A00(X - WINDOW->MARGIN_X, Y, WIDTH, HEIGHT, ACTIVE);
  }
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}

#pragma opt_common_subs off
#pragma force_active on
// draws the cursor of a grid and the panel behind the cell it is on
extern "C" void GridDrawCursor(V8029B814 *WINDOW, BasesListProc *OWNER) {
  s16 WIDTH;
  s16 X;
  s16 Y;

  WINDOW->V3(OWNER);
  WIDTH = cell_width(WINDOW);
  s32 LEFT = WIDTH * (s16)(WINDOW->SELECTED % WINDOW->COLUMNS);
  X = LEFT + WINDOW->MARGIN_X;
  move_and_draw(WINDOW, OWNER, WIDTH, X, Y);
}
#pragma pop
PORT_C_BEGIN

/* tu file GridDrawFrame */
#pragma push
PORT_C_END
#pragma cplusplus on
extern "C" {
void ShopFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS);
}
#pragma force_active on
extern "C" {
// draws the frame of a grid
void GridDrawFrame(V8029B814 *WINDOW, BasesListProc *OWNER) {
  WINDOW->V2(OWNER);
  if (WINDOW->SHOW_FRAME != 0) {
    ShopFrameDraw(0, 0, WINDOW->RIGHT - WINDOW->LEFT, WINDOW->BOTTOM - WINDOW->TOP, 0xE6, 0x10);
  }
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file GridDrawCellPanel */
#pragma push
#pragma force_active on
// the panel behind the cell the cursor is on
void GridDrawCellPanel(void *WINDOW, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s32 PULSES) {
  DrawMenuGlow(X + (WIDTH >> 1), Y + (HEIGHT >> 1), WIDTH, 0x17, 0x19, 0x4C, PULSES);
}
#pragma pop

/* tu file GridCursorPosition */
#pragma push
#pragma use_lmw_stmw on
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// where the help window points to on the screen, the text of the cell the cursor is on
#ifdef __MWERKS__
extern "C" void GridCursorPosition(Pos__10 *OUT, const V8029B814 *WINDOW) {
  Pt8014071C ON_SCREEN;
  Pt8014071C POINT;
  s16 COLUMNS = grid_columns(WINDOW);
  s16 X = divide((s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT), COLUMNS) * (s16)(grid_cell(WINDOW) % COLUMNS) - -WINDOW->MARGIN_X;
  s16 HEIGHT = grid_height(WINDOW);
  s16 Y = HEIGHT * (s16)(grid_cell(WINDOW) / COLUMNS) - -(s32)WINDOW->MARGIN_Y;
  s32 FONT_HEIGHT = TextLineHeight(-1, K_1);
  POINT.X = X;
  POINT.Y = Y + (s16)(((s16)HEIGHT - FONT_HEIGHT) >> 1);
  *OUT = *WindowToScreen(window_record(WINDOW), &ON_SCREEN, &POINT);
}
#else
extern "C" void GridCursorPosition(Pos__10 *OUT, const V8029B814 *WINDOW) {
  const CtorSize POSITION = WINDOW->V8029B814::V9_80135A54();
  *OUT = Pos__10(POSITION.x, POSITION.y);
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file GridFitHeight */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
extern "C" {
// makes the window as high as its rows need
void GridFitHeight(V8029B814 *WINDOW) {
  s16 COLUMNS = WINDOW->COLUMNS;
  s16 ROWS = (COLUMNS - 1 + WINDOW->V10_8029B844()) / COLUMNS;
  WINDOW->BOTTOM = WINDOW->TOP + (s16)(0x10 + WINDOW->MARGIN_Y * 2 + ROWS * WINDOW->ROW_HEIGHT);
  WINDOW->setInner(2, 8, (s16)(WINDOW->RIGHT - WINDOW->LEFT) - 2, (s16)(WINDOW->BOTTOM - WINDOW->TOP) - 8);
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ForgeStatDestroy */
#pragma push
// the window of the forge's stats as its destructor sees it, with the table of the class it is just then
typedef struct { void *TABLE; u8 PAD4[0x5C]; ItemSlot ITEM; } DyingForgeWindow;
#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

#pragma force_active on
// the destructor of the window with the forge's stats
DyingForgeWindow *ForgeStatDestroy(DyingForgeWindow *WINDOW, s16 DELETES) {
  if (WINDOW != NULL) {
    WINDOW->TABLE = lbl_8029B760;
    ItemSlotDestroy(&WINDOW->ITEM, -1);
    if (WINDOW != NULL) {
      WINDOW->TABLE = VTABLE_ADDRESS_8028E1BC(__vt__9V8029B814);
      if (WINDOW != NULL) {
        WINDOW->TABLE = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
        if (WINDOW != NULL) {
          WINDOW->TABLE = __vt__9V80299D84;
        }
      }
    }
    if (DELETES > 0) __dl__FPv(WINDOW);
  }
  return WINDOW;
}
#pragma pop

/* tu file ForgeStatCount */
#pragma push
#pragma force_active on
// how many stats the forge can change
s32 ForgeStatCount(void) {
    return FORGE_END;
}
#pragma pop

/* tu file __ct__9V8029B814Flllll */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on

#ifndef __MWERKS__
extern "C" s32 GridNoHelpText(void);

extern "C" void *lbl_8027FA1C[];

ForgeCatalogWindow::ForgeCatalogWindow(s32 FAMILY_INDEX, s32 X, s32 Y, s32 W, s32 H, s32 LAYER)
  : ForgeSelectionWindow(X, Y, W, H, LAYER), FAMILY(FAMILY_INDEX) {
  char KEY[24];
  sprintf(KEY, "FSHOP_ITEMS_C%02d", lbl_8033A708.CHAPTER);
  MODULE = IdentFind(KEY);
}

const char *ForgeCatalogWindow::name(s32 INDEX) const {
  const s32 WORD = (FAMILY * FORGE_WARES + INDEX) * 2;
  if (MODULE == NULL) return static_cast<const char *>(lbl_8027FA1C[WORD]);
  return PORT_BPTR(char, static_cast<const PORT_BP32(char) *>(MODULE)[WORD]);
}

const char *ForgeCatalogWindow::label(s32 INDEX) const {
  const s32 WORD = (FAMILY * FORGE_WARES + INDEX) * 2 + 1;
  if (MODULE == NULL) return static_cast<const char *>(lbl_8027FA1C[WORD]);
  return PORT_BPTR(char, static_cast<const PORT_BP32(char) *>(MODULE)[WORD]);
}

const ItemRec *ForgeCatalogWindow::selected() const {
  s16 COUNT = 0;
  for (s32 i = 0; i < FORGE_WARES; i++) {
    const char *NAME = name(i);
    if (NAME != NULL && COUNT++ == SELECTED) {
      return static_cast<const ItemRec *>(ItemGetByIID(NAME));
    }
  }
  return NULL;
}

s16 ForgeCatalogWindow::V10_8029B844() const {
  s16 COUNT = 0;
  for (s32 i = 0; i < FORGE_WARES; i++) COUNT += name(i) != NULL;
  return COUNT;
}

void ForgeCatalogWindow::V4(BasesListProc *OWNER) {
  V12_80135988(OWNER);
  V3(OWNER);
  const s16 WIDTH = (s16)(CLIENT_RIGHT - CLIENT_LEFT) / COLUMNS;
  const s16 TOP = MARGIN_Y + ((ROW_HEIGHT - TextLineHeight(-1, K_1)) >> 1);
  const s16 TEXT_Y = TOP + ((0x18 - TextLineHeight(-1, K_1)) >> 1);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateEnd();
  s16 COUNT = 0;
  for (s32 i = 0; i < FORGE_WARES; i++) {
    const char *NAME = name(i);
    if (NAME == NULL) continue;
    const ItemRec *ITEM = static_cast<const ItemRec *>(ItemGetByIID(NAME));
    const s16 X = MARGIN_X + WIDTH * (COUNT % COLUMNS);
    const s16 ROW_Y = ROW_HEIGHT * (COUNT / COLUMNS);
    if (ITEM != NULL) IconSheetDraw(lbl_802FA7E8, (s16)(X), (s16)(TOP + ROW_Y), ITEM->ICON + 0x61);
    Gfx2DStateBegin();
    Gfx2DStateTexture(0, DRAW_FLAGS | 0x13);
    Gfx2DStateEnd();
    TextQueueStyled(X + 0x18, TEXT_Y + ROW_Y, 0xE, 1, 0, MessageGet(label(i)), K_1, K_0);
    COUNT++;
  }
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}

s16 ForgeFamilyWindow::V10_8029B844() const { return 5; }

s32 ForgeFamilyWindow::V8_80135E20() {
  return (s32)(sptr)lbl_8029B738[SELECTED];
}

void ForgeFamilyWindow::V4(BasesListProc *OWNER) { ForgeFamilyDraw(this, OWNER); }

void ForgeSelectionWindow::V6() {
  if (V10_8029B844() == 0) return;
  GridMoveCursor(this);
}

PORT_C_ENTRY ForgeCatalogWindow *ForgeCatalogConstruct(s32 FAMILY, s32 X, s32 Y, s32 W, s32 H, s32 LAYER) {
  return new ForgeCatalogWindow(FAMILY, X, Y, W, H, LAYER);
}

PORT_C_ENTRY ForgeFamilyWindow *ForgeFamiliesNew(s32 X, s32 Y, s32 W, s32 H, s32 LAYER) {
  return new ForgeFamilyWindow(X, Y, W, H, LAYER);
}

V8029B814::~V8029B814() {}

s32 V8029B814::V8_80135E20() { return GridNoHelpText(); }

CtorSize V8029B814::V9_80135A54() const {
  const s16 ROW = SELECTED / COLUMNS;
  const s16 COLUMN = SELECTED % COLUMNS;
  const s16 WIDTH = (s16)(CLIENT_RIGHT - CLIENT_LEFT) / COLUMNS;
  const s16 FONT_HEIGHT = TextLineHeight(-1, K_1);
  CtorSize POSITION = {
    (s16)(WIDTH * COLUMN + MARGIN_X),
    (s16)(ROW_HEIGHT * ROW + MARGIN_Y + ((ROW_HEIGHT - FONT_HEIGHT) >> 1))
  };
  return client_position(POSITION);
}

void V8029B814::V11_80135A00(s16 X, s16 Y, s16 W, s16 H, u8 PULSES) {
  GridDrawCellPanel(this, X, Y, W, H, PULSES);
}

void V8029B814::V12_80135988(BasesListProc *OWNER) { GridDrawFrame(this, OWNER); }

void V8029B814::V7(BasesListProc *) { GridInput(this); }

void V8029B814::V5(BasesListProc *OWNER) { GridDrawCursor(this, OWNER); }
#endif

V8029B814::V8029B814(s32 X, s32 Y, s32 W, s32 H, s32 LAYER) : V8029C298(X, Y, W, H, LAYER, K_1) {
  SHOW_CURSOR = 1;
  SHOW_FRAME = 1;
  SELECTED = 0;
  CURSOR_X = -1;
  CURSOR_Y = -1;
  COLUMNS = 2;
  ROW_HEIGHT = 0x30;
  MARGIN_X = 0x10;
  MARGIN_Y = 0;
  setInner(2, 8, (s16)(RIGHT - LEFT) - 2, (s16)(BOTTOM - TOP) - 8);
}
#pragma pop
PORT_C_BEGIN
#pragma pop
#pragma push
#pragma force_active on
PORT_SECTION(".rodata") FamilyCells lbl_8027F9E0 = {{
  {0, 0, 0x10, 0, NULL}, {0, 0, 0x11, 0, NULL}, {0, 0, 0x12, 0, NULL}, {0, 0, 0x13, 0, NULL}, {0, 0, 0x3A, 0, NULL}
}};
#pragma pop

#pragma push
#pragma force_active on
// what is on sale in a chapter without a list of its own, two words for each of the nine weapons of a family
PORT_SECTION(".rodata") void * lbl_8027FA1C[90] = {(void *)"IID_IRONSWORD", (void *)"MDV_IRN", (void *)"IID_SLIMSWORD", (void *)"MDV_SLM", (void *)"IID_STEELSWORD", (void *)"MDV_STL", (void *)"IID_SILVERSWORD", (void *)"MDV_SLV", (void *)0x00000000, (void *)"MDV_HND", (void *)0x00000000, (void *)"MDV_FI", (void *)0x00000000, (void *)"MDV_TH", (void *)0x00000000, (void *)"MDV_WD", (void *)0x00000000, (void *)"MDV_LIT", (void *)"IID_IRONLANCE", (void *)"MDV_IRN", (void *)"IID_SLIMLANCE", (void *)"MDV_SLM", (void *)"IID_STEELLANCE", (void *)"MDV_STL", (void *)"IID_SILVERLANCE", (void *)"MDV_SLV", (void *)"IID_HANDSPEAR", (void *)"MDV_HND", (void *)0x00000000, (void *)"MDV_FI", (void *)0x00000000, (void *)"MDV_TH", (void *)0x00000000, (void *)"MDV_WD", (void *)0x00000000, (void *)"MDV_LIT", (void *)"IID_IRONAXE", (void *)"MDV_IRN", (void *)0x00000000, (void *)"MDV_SLM", (void *)"IID_STEELAXE", (void *)"MDV_STL", (void *)"IID_SILVERAXE", (void *)"MDV_SLV", (void *)"IID_HANDAXE", (void *)"MDV_HND", (void *)0x00000000, (void *)"MDV_FI", (void *)0x00000000, (void *)"MDV_TH", (void *)0x00000000, (void *)"MDV_WD", (void *)0x00000000, (void *)"MDV_LIT", (void *)"IID_IRONBOW", (void *)"MDV_IRN", (void *)0x00000000, (void *)"MDV_SLM", (void *)"IID_STEELBOW", (void *)"MDV_STL", (void *)"IID_SILVERBOW", (void *)"MDV_SLV", (void *)0x00000000, (void *)"MDV_HND", (void *)0x00000000, (void *)"MDV_FI", (void *)0x00000000, (void *)"MDV_TH", (void *)0x00000000, (void *)"MDV_WD", (void *)0x00000000, (void *)"MDV_LIT", (void *)0x00000000, (void *)"MDV_IRN", (void *)0x00000000, (void *)"MDV_SLM", (void *)0x00000000, (void *)"MDV_STL", (void *)0x00000000, (void *)"MDV_SLV", (void *)0x00000000, (void *)"MDV_HND", (void *)"IID_FIRE", (void *)"MDV_FI", (void *)"IID_THUNDER", (void *)"MDV_TH", (void *)"IID_WIND", (void *)"MDV_WD", (void *)"IID_LIGHTNING", (void *)"MDV_LIT"};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029B738[5] = {(void *)"MH_BSWORD", (void *)"MH_BLANCE", (void *)"MH_BAXE", (void *)"MH_BBOW", (void *)"MH_BMAGIC"};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029B74C[5] = {(void *)"MH_BATK", (void *)"MH_BHIT", (void *)"MH_BCRIT", (void *)"MH_BWGT", (void *)"MH_IEND"};
#pragma pop

s32 PlainWindowFindChildNone(void);
#include "game/menu/window_slots.h"
#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029B760[15] = {(void *)0x00000000, (void *)0x00000000, (void *)&ForgeStatDestroy, (void *)&PlainWindowFindChildNone, (void *)&WindowSetOrigin, (void *)&WindowSetClientOrigin, (void *)&ForgeStatDraw, (void *)&ForgeStatDrawCursor, (void *)&ForgeStatMoveCursor, (void *)&ForgeStatInput, (void *)&ForgeStatGetHelpText, (void *)&ForgeStatCursorPosition, (void *)&ForgeStatCount, (void *)&ForgeStatDrawRowPanel, (void *)&ForgeStatDrawFrame};
#pragma pop

void **ForgeCatalogDestroy(void **arg0, s16 arg1);
#ifdef __MWERKS__
extern char GridNoHelpText[];
#endif
#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029B79C[15] = {(void *)0x00000000, (void *)0x00000000, (void *)&ForgeCatalogDestroy, (void *)&PlainWindowFindChildNone, (void *)&WindowSetOrigin, (void *)&WindowSetClientOrigin, (void *)&ForgeCatalogDraw, (void *)&GridDrawCursor, (void *)&GridMoveCursor, (void *)&GridInput, (void *)&GridNoHelpText, (void *)&GridCursorPosition, (void *)&ForgeCatalogCount, (void *)&GridDrawCellPanel, (void *)&GridDrawFrame};
#pragma pop
PORT_C_END
