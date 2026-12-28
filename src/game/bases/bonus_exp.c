#include "m2c/m2c_prelude.h"
#include "game/event/event_pad.h"
#include "game/game_new.h"
#include "game/map/game_state.h"
#include "game/bases/bases_work.h"
#include "game/window_and_item_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/native_vtbl.h"
#include "game/unit/unit_record.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/port_os_clock.h"
#include "game/unit/skill_ids.h"
#include "game/text/text_colors.h"
#include "game/unit/unit_ids.h"
#include "game/proto/text_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/menu_and_prompt_slots.h"
#include "game/proto/Prim2D.h"
#include "game/proto/unit_stats.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bonus_exp.h"

// the window of the base where bonus experience is given to a unit (Ctor801C1AC4): F3E is what the unit gets, F3C what would be left

#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings in the original's order. the function itself is stripped
static void tu_pool_lbl_802821F8(const char **P) {
  P[0] = "\202\310\202\265";
  P[1] = "\203v\203\214\203C\203\204\201[";
  P[2] = "\202b\202o";
  P[3] = "-";
  P[4] = "C";
  P[5] = "B";
  P[6] = "A";
  P[7] = "SFX_SYS_ALLOT_EVENT_EXP1";
  P[8] = "MESS_EDU_EXP_BONUS";
  P[9] = "MESS_SHOPINFO_BEXP";
  P[10] = "+";
  P[11] = "BMI_LV";
  P[12] = "%2d";
  P[13] = "BMI_EX";
  P[14] = "\201|\201|";
}

// what experience costs a unit in bonus experience
static inline void get_exp_cost(Unit802BB9C4 *UNIT, s16 EXP, s16 *COST) {
  if (EXP == 0) {
    *COST = 0;
  } else {
    *COST = 0.5f + UnitGetBonusExpCost(UNIT, EXP);
    if (UnitTstSkill(UNIT->SKILLS, SID_FRAC90)) {
      *COST = *COST * 10 / 7;
    }
    if (UnitTstSkill(UNIT->SKILLS, SID_ELITE)) {
      *COST = *COST / 2;
    }
    if (*COST < 1) {
      *COST = 1;
    }
  }
}

static inline s16 exp_cost(Unit802BB9C4 *UNIT, s16 EXP) {
  s16 COST;
  get_exp_cost(UNIT, EXP, &COST);
  return COST;
}

#pragma push
// matching note: the level cost calculation written in several spellings with (int)LEVEL and == 0U casts
// it changes no behaviour, plainer code compiles to different instructions

// puts the two numbers of BonusExpLayOut first, as the original has them. it is stripped
void SEED_8017DF38(s16 *P, s16 H) {
  P[0] = 0.666666687f * H - 38.0f;
  P[1] = 0.666666687f * H + 28.0f;
}

#pragma use_lmw_stmw on

static inline s16 exp_of(const Rec8017F164 *WINDOW) { return WINDOW->EXP; }

static inline s16 round_cost(f32 VALUE) { s16 COST = (0.5f) + VALUE; return COST; }

static inline s16 cost_of(Unit802BB9C4 *UNIT, s16 EXP) {
  s16 COST;
  if (EXP == 0) {
    COST = 0;
  } else {
    COST = round_cost(UnitGetBonusExpCost(UNIT, EXP));
    if ((u8)UnitTstSkill(UNIT->SKILLS, SID_FRAC90)) {
      COST = COST * 10 / 7;
    }
    if ((u8)UnitTstSkill(UNIT->SKILLS, SID_ELITE)) {
      COST = COST / 2;
    }
    if (COST < 1) {
      COST = 1;
    }
  }
  return COST;
}

static inline u32 can_raise_more(Rec8017F164 *WINDOW) {
  s32 BEXP;
  s16 COST;
  s16 EXP;
  u32 CAN_RAISE;

  CAN_RAISE = UnitGetExpRoom(WINDOW->UNIT) - WINDOW->EXP > 0;
  if (CAN_RAISE) {
    EXP = WINDOW->EXP + 1;
    BEXP = lbl_8033A708.BEXP;
    COST = cost_of(WINDOW->UNIT, EXP);
    CAN_RAISE = COST <= BEXP;
  }
  return CAN_RAISE;
}

static inline u32 can_raise_at_once(Rec8017F164 *WINDOW, s16 CURRENT) {
  s32 BEXP;
  Unit802BB9C4 *UNIT;
  s16 COST;
  s16 EXP;
  u32 CAN_RAISE;

  CAN_RAISE = UnitGetExpRoom(WINDOW->UNIT) - CURRENT > 0;
  if (CAN_RAISE) {
    EXP = WINDOW->EXP + 1;
    BEXP = lbl_8033A708.BEXP;
    UNIT = WINDOW->UNIT;
    if (EXP == 0U) {
      COST = 0;
    } else {
      COST = round_cost(UnitGetBonusExpCost(UNIT, (int)EXP));
      if ((u8)UnitTstSkill(UNIT->SKILLS, SID_FRAC90)) {
        COST = COST * 10 / 7;
      }
      if ((u8)UnitTstSkill(UNIT->SKILLS, SID_ELITE)) {
        COST = COST / 2;
      }
      if (COST < 1) {
        COST = 1;
      }
    }
    CAN_RAISE = COST <= BEXP;
  }
  return CAN_RAISE;
}

static inline void update_bexp(Rec8017F164 *WINDOW) {
  s32 BEXP;
  Unit802BB9C4 *UNIT;
  s16 COST;
  s16 EXP;
  EXP = exp_of(WINDOW);
  BEXP = lbl_8033A708.BEXP;
  UNIT = WINDOW->UNIT;
  if (EXP == 0) {
    COST = 0;
  } else {
    COST = round_cost(UnitGetBonusExpCost(UNIT, EXP));
    if ((u8)UnitTstSkill(UNIT->SKILLS, SID_FRAC90)) {
      COST = COST * 10 / 7;
    }
    if ((u8)UnitTstSkill(UNIT->SKILLS, SID_ELITE)) {
      COST = COST / 2;
    }
    if (COST < 1) {
      COST = 1;
    }
  }
  WINDOW->EXP_LEFT = BEXP - (s32)COST;
}

static inline void lower(Rec8017F164 *WINDOW) {
  WINDOW->EXP--;
  update_bexp(WINDOW);
}
// up and down change the experience by a point, right and left up to the next level or as far as it goes
#pragma force_active on
void BonusExpInput(Rec8017F164 *WINDOW) {
  u32 CAN_RAISE;
  s16 CURRENT;
  s32 REPEATED;
  if (!event_has_input()) {
    REPEATED = PLAYER_PAD->rep;
    {
      s32 BEXP;
      Unit802BB9C4 *UNIT;
      s16 COST;
      s16 EXP;

      CAN_RAISE = UnitGetExpRoom(WINDOW->UNIT) - WINDOW->EXP > 0;
      if (CAN_RAISE) {
        EXP = WINDOW->EXP + 1;
        BEXP = lbl_8033A708.BEXP;
        UNIT = WINDOW->UNIT;
        if (EXP == 0) {
          COST = 0;
        } else {
          COST = round_cost(UnitGetBonusExpCost(UNIT, EXP));
          if ((u8)UnitTstSkill(UNIT->SKILLS, SID_FRAC90)) {
            COST = COST * 10 / 7;
          }
          if ((u8)UnitTstSkill(UNIT->SKILLS, SID_ELITE)) {
            COST = COST / 2;
          }
          if (COST < 1) {
            COST = 1;
          }
        }
        CAN_RAISE = COST <= BEXP;
      }
    }
    if ((u8)CAN_RAISE && (REPEATED & PAD_ANY_UP)) {
      WINDOW->EXP++;
      update_bexp(WINDOW);
      SFXPlay("SFX_SYS_ALLOT_EVENT_EXP1", 100);
      WINDOW->UP_ARROW.JUMP_TICK = 1;
      WINDOW->UP_ARROW.JUMPS = 1;
      return;
    }
    CURRENT = exp_of(WINDOW);
    if (CURRENT > 0 && (REPEATED & PAD_ANY_DOWN)) {
      WINDOW->EXP = WINDOW->EXP - 1;
      update_bexp(WINDOW);
      SFXPlay("SFX_SYS_ALLOT_EVENT_EXP1", 100);
      WINDOW->DOWN_ARROW.JUMP_TICK = 1;
      WINDOW->DOWN_ARROW.JUMPS = 1;
      return;
    }
    if ((u8)can_raise_at_once(WINDOW, CURRENT) && (REPEATED & PAD_ANY_RIGHT)) {
      while ((u8)can_raise_more(WINDOW)) {
        WINDOW->EXP++;
        update_bexp(WINDOW);
        {
          s32 HAS = UnitGetExp(WINDOW->UNIT);
          if (HAS + WINDOW->EXP == 100) {
            break;
          }
        }
      }
      SFXPlay("SFX_SYS_ALLOT_EVENT_EXP1", 100);
      WINDOW->UP_ARROW.JUMP_TICK = 1;
      WINDOW->UP_ARROW.JUMPS = 1;
      return;
    }
    if ((s16)WINDOW->EXP > 0 && (REPEATED & PAD_ANY_LEFT)) {
      while ((s16)WINDOW->EXP > 0) {
        lower(WINDOW);
        {
          s32 HAS = UnitGetExp(WINDOW->UNIT);
          if (HAS + WINDOW->EXP == 100) {
            break;
          }
        }
      }
      SFXPlay("SFX_SYS_ALLOT_EVENT_EXP1", 100);
      WINDOW->DOWN_ARROW.JUMP_TICK = 1;
      WINDOW->DOWN_ARROW.JUMPS = 1;
    }
  }
}
#pragma pop

#pragma push
#pragma cplusplus on
#include "game/vslots.h"

extern "C" {
static inline void draw_arrows(Ctor801C1AC4 *WINDOW) {
  WINDOW->UP_ARROW.draw_arrow(WINDOW->DRAW_FLAGS);
  WINDOW->DOWN_ARROW.draw_arrow(WINDOW->DRAW_FLAGS);
}
}
#pragma cplusplus off
// whether the unit can get one more point and there is enough for it
static inline void can_raise(struct Ctor801C1AC4 *WINDOW, s32 *RESULT) {
  *RESULT = UnitGetExpRoom(WINDOW->UNIT) - WINDOW->EXP > 0;
  if (*RESULT) {
    s16 EXP = WINDOW->EXP + 1;
    Unit802BB9C4 *UNIT = WINDOW->UNIT;
    s32 BEXP = lbl_8033A708.BEXP;
    *RESULT = exp_cost(UNIT, EXP) <= BEXP;
  }
}

static inline u8 takes_input(const Proc802B0BB8 *OWNER) {
  u8 TAKES = 0;
  if (OWNER->HOLD == 0 && OWNER->FREEZE == 0) {
    TAKES = 1;
  }
  return TAKES;
}

static inline void *top_window(const BasesListProc *OWNER) {
  const LinkList *LIST = &OWNER->W.LIST;
  return LIST->COUNT != 0 ? ((const LinkPtr *)LIST->END.PREV)->VAL : NULL;
}

// the pad works on this window, the last one of its owner
static inline void has_input(struct Ctor801C1AC4 *WINDOW, BasesListProc *OWNER, s32 *HAS) {
  *HAS = 0;
  if (takes_input((const Proc802B0BB8 *)OWNER)) {
    if (top_window(OWNER) == WINDOW) {
      *HAS = 1;
    }
  }
}

typedef struct { s32 VALUE; } Focus;
#pragma use_lmw_stmw on
#pragma optimization_level 2
#pragma force_active on
// the two arrows, for as long as the number can go up and down
void BonusExpDrawArrows(Rec8017F164 *WINDOW, BasesListProc *OWNER) {
  Focus FOCUS;
  s32 CAN_RAISE;
  u8 CAN_LOWER;

  has_input(WINDOW, OWNER, &FOCUS.VALUE);
  CAN_RAISE = FOCUS.VALUE;
  if ((u8)FOCUS.VALUE) {
    can_raise(WINDOW, &CAN_RAISE);
  }
  WINDOW->UP_ARROW.SHOWN = CAN_RAISE;
  CAN_LOWER = 0;
  if ((u8)FOCUS.VALUE && (s16)WINDOW->EXP > 0) {
    CAN_LOWER = 1;
  }
  WINDOW->DOWN_ARROW.SHOWN = CAN_LOWER;
  draw_arrows(WINDOW);
}
#pragma pop

#pragma push
// matching note: two (s16) identity casts on the s16 bonus() accessor
// it changes no behaviour, plainer code compiles to different instructions
#pragma cplusplus on
#include "game/proto/text_draw.h"
#pragma force_active off

extern "C" {
#ifdef PORT_GAME_SDK
u32 OSGetTick(void);
f64 cos(f64);
#endif
void BonusExpFrameDraw(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4, u16 arg5);
#ifdef __MWERKS__
void LargeNumberDraw(s16, s16, s32, s16, s32);
#else
void LargeNumberDraw(s16 x, s32 y, s32 align, s32 value, s32 mode);
#endif
void BonusExpArrowDraw(s16, s32, s32, s32);
}

static inline u8 has_input_now(Ctor801C1AC4 *WINDOW, BasesListProc *OWNER) {
  u8 RESULT = 0;
  if (takes_input((const Proc802B0BB8 *)OWNER) && top_window(OWNER) == WINDOW) {
    RESULT = 1;
  }
  return RESULT;
}

#define BUS_CLOCK (GAME_OS_BUS_CLOCK)

#pragma use_lmw_stmw on
#pragma opt_common_subs off
// draws the window: the bonus experience that is left, the points for the unit, and its level and experience with them
#pragma force_active on
extern "C" void BonusExpDraw(Ctor801C1AC4 *WINDOW, BasesListProc *OWNER) {
  s16 LEFT_X;
  s16 LEFT_Y;
  Unit802BB9C4 *UNIT;
  s16 HEIGHT;
  s16 QUARTER;
  s16 NUMBER_Y;
  s32 TEXT_WIDTH;
  s16 ROW_Y;
  s16 X;
  char *TEXT;
  char *LEVEL_LABEL;
  char *EXP_LABEL;
  u8 HAS_INPUT;

  WINDOW->V2(OWNER);
  BonusExpFrameDraw(0, 0, WINDOW->RIGHT - WINDOW->LEFT, WINDOW->BOTTOM - WINDOW->TOP, 0xFF, 0x10);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-1.0f);
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 3);
  Gfx2DStateEnd();
  TEXT = MessageGet("MESS_EDU_EXP_BONUS");
  TextQueue(0x22, ((0x20 - TextLineHeight(-1, 1.0f)) >> 1) + 0x10, TEXT_GOLD, TEXT);
  LEFT_X = (s16)(WINDOW->RIGHT - WINDOW->LEFT) - 0x34;
  LEFT_Y = ((0x20 - TextLineHeight(-1, 1.0f)) >> 1) + 0x10;
  Gfx2DBeginDraw(6);
  Gfx2DSetNumber(LEFT_X, LEFT_Y, 0, 0, WINDOW->EXP_LEFT);
  Gfx2DEndDraw();
  TextQueue(LEFT_X + 8, LEFT_Y, TEXT_GOLD, MessageGet("MESS_SHOPINFO_BEXP"));
  WINDOW->V3(OWNER);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-1.0f);
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 3);
  Gfx2DStateEnd();
  QUARTER = (s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) >> 2;
  HEIGHT = WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP;
  ROW_Y = 0.666666687f * HEIGHT - (TextLineHeight(-1, 1.0f) >> 1);
  NUMBER_Y = 0.666666687f * (s16)(WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP) - 16.0f;
  TextQueue(QUARTER - 0x20, ROW_Y, TEXT_GOLD, "+");
  LargeNumberDraw(QUARTER + 0x20, NUMBER_Y + 2, 2, (s16)WINDOW->bonus(), 0x10);
  HAS_INPUT = has_input_now(WINDOW, OWNER);
  UNIT = WINDOW->UNIT;
  X = (s16)(((s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) >> 1) - 0x10);
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 3);
  Gfx2DStateEnd();
  LEVEL_LABEL = MessageGet("BMI_LV");
  TEXT_WIDTH = TextWidth(LEVEL_LABEL, -1, 1.0f);
  TextQueueStyled(X, ROW_Y, TEXT_GOLD, 1, 0, LEVEL_LABEL, 1.0f, 0.0f);
  X += TEXT_WIDTH + 4;
  if (UnitGetExp(UNIT) != EXP_NONE && UnitGetExp(UNIT) + WINDOW->bonus() >= 100) {
    f32 PHASE;
    f32 BOUNCE;
    s32 LEVEL = UNIT->SLEVEL;
    s32 SHOWN = 1;
    if (LEVEL < LEVEL_CAP) {
      SHOWN = LEVEL + 1;
    }
    TextQueueStyled(X, ROW_Y, TEXT_YELLOW, 1, 0, "%2d", 1.0f, 0.0f, (u8)SHOWN);
    PHASE = (f32)((OSGetTick() / ((BUS_CLOCK >> 2) / 1000)) % 1000) / 1000.0f;
    if (HAS_INPUT) {
      f32 WAVE = (f32)cos(6.28318548f * PHASE);
      f64 DISTANCE = __fabs(4.0f * WAVE);
      BOUNCE = DISTANCE;
    } else {
      BOUNCE = 0.0f;
    }
    BonusExpArrowDraw(X + 0x18, (f32)(s16)ROW_Y - BOUNCE, 1, 0x10);
  } else {
    TextQueueStyled(X, ROW_Y, TEXT_WHITE, 1, 0, "%2d", 1.0f, 0.0f, UNIT->SLEVEL);
  }
  X += 0x30;
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 3);
  Gfx2DStateEnd();
  EXP_LABEL = MessageGet("BMI_EX");
  TEXT_WIDTH = TextWidth(EXP_LABEL, -1, 1.0f);
  TextQueueStyled(X, ROW_Y, TEXT_GOLD, 1, 0, EXP_LABEL, 1.0f, 0.0f);
  X += TEXT_WIDTH + 4;
  const s16 BONUS = WINDOW->bonus();
  if (BONUS != 0) {
    u8 TOTAL = UnitGetExp(UNIT);
    TOTAL += BONUS;
    if (TOTAL >= 100) {
      // the last level of a promoted unit
      if (UnitGetFightLevel(UNIT) == 2 * LEVEL_CAP - 1) {
        TOTAL = EXP_NONE;
      } else {
        TOTAL -= 100;
      }
    }
    if (TOTAL != EXP_NONE) {
      TextQueueStyled(X, ROW_Y, TEXT_YELLOW, 1, 0, "%2d", 1.0f, 0.0f, TOTAL);
    } else {
      TextQueueStyled(X, ROW_Y, TEXT_YELLOW, 1, 0, "\201|\201|", 1.0f, 0.0f);
    }
  } else {
    if (UnitGetExp(UNIT) != EXP_NONE) {
      TextQueueStyled(X, ROW_Y, TEXT_WHITE, 1, 0, "%2d", 1.0f, 0.0f, UnitGetExp(UNIT));
    } else {
      TextQueueStyled(X, ROW_Y, TEXT_WHITE, 1, 0, "\201|\201|", 1.0f, 0.0f);
    }
  }
}
#pragma pop

#ifndef __MWERKS__
void Ctor801C1AC4::V7(BasesListProc *) {
  BonusExpInput(this);
}

void Ctor801C1AC4::V4(BasesListProc *OWNER) {
  BonusExpDraw(this, OWNER);
}

void Ctor801C1AC4::V5(BasesListProc *OWNER) {
  BonusExpDrawArrows(this, OWNER);
}
#endif

#pragma push
#pragma cplusplus on
#include "game/bases/bonus_exp_window.h"
#include "game/menu/window_client_position.h"
extern "C" {
// where the number is on the screen, for the help
#pragma force_active on
void BonusExpGetHelpPlace(Pos__10 *PLACE, const Ctor801C1AC4 *WINDOW) {
  window_client_position_out(PLACE, WINDOW, (s16)(WINDOW->RIGHT - WINDOW->LEFT) >> 2, (s16)(WINDOW->BOTTOM - WINDOW->TOP) >> 1);
}
}
#pragma pop

#pragma push
#pragma force_active on
// the cost of experience for the unit of the window
s16 BonusExpGetCost(const void *WINDOW, s16 EXP) {
  s16 COST;
  get_exp_cost(((const Rec8017F164 *)WINDOW)->UNIT, EXP, &COST);
  return COST;
}

s16 UnitGetExpCost(Unit802BB9C4 *UNIT, s32 EXP) {
  s16 COST;

  if ((s16)EXP == 0) {
    return 0;
  }
  COST = 0.5f + UnitGetBonusExpCost(UNIT, EXP);
  if (UnitTstSkill(UNIT->SKILLS, SID_FRAC90)) {
    COST = (COST * 10) / 7;
  }
  if (UnitTstSkill(UNIT->SKILLS, SID_ELITE)) {
    COST = COST / 2;
  }
  if (COST < 1) {
    COST = 1;
  }
  return COST;
}

// whether the unit can get one more point
PORT_C_ENTRY u32 BonusExpCanRaise(Rec8017F164 *WINDOW) {
  s32 BEXP;
  Unit802BB9C4 *UNIT;
  s16 COST;
  s16 EXP;
  u32 CAN_RAISE;

  CAN_RAISE = UnitGetExpRoom(WINDOW->UNIT) - WINDOW->EXP > 0;
  if (CAN_RAISE) {
    EXP = WINDOW->EXP + 1;
    UNIT = WINDOW->UNIT;
    BEXP = lbl_8033A708.BEXP;
    get_exp_cost(UNIT, EXP, &COST);
    CAN_RAISE = COST <= BEXP;
  }
  return CAN_RAISE;
}
#pragma pop

#pragma push
#pragma cplusplus on

#include "game/menu/vobj28.h"

// the window as its destructor sees it
struct BonusExpWindow {
  void *VTABLE;
  u8 PAD[0x40];
  VObj28 ARROW_UP;
  VObj28 ARROW_DOWN;
};

extern "C" {
#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

#pragma force_active on
BonusExpWindow *BonusExpDelete(BonusExpWindow *WINDOW, s16 FREE) {
  if (WINDOW != NULL) {
    WINDOW->VTABLE = VTABLE_ADDRESS_8028E1BC(__vt__12Ctor801C1AC4);
    if (&WINDOW->ARROW_DOWN != NULL) {
      *(void **)&WINDOW->ARROW_DOWN = VTABLE_ADDRESS_8028E1BC(__vt__9V8029F5E0);
      WINDOW->ARROW_DOWN.v2();
    }
    if (&WINDOW->ARROW_UP != NULL) {
      *(void **)&WINDOW->ARROW_UP = VTABLE_ADDRESS_8028E1BC(__vt__9V8029F5E0);
      WINDOW->ARROW_UP.v2();
    }
    if (WINDOW != NULL) {
      WINDOW->VTABLE = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
      if (WINDOW != NULL) {
        WINDOW->VTABLE = __vt__9V80299D84;
      }
    }
    if (FREE > 0) __dl__FPv(WINDOW);
  }
  return WINDOW;
}
}
#pragma pop

#pragma push
// the window as far as its layout goes
typedef struct MenuRect8017F358 {
  u8 PAD[0xA];
  s16 LEFT, TOP, RIGHT, BOTTOM;
  s16 CLIENT[4];
  u8 PAD2[0x52 - 0x1A];
  s16 ARROW_UP[3];
  u8 PAD3[0x7A - 0x58];
  s16 ARROW_DOWN[3];
} MenuRect8017F358;

static inline s16 width(MenuRect8017F358 *WINDOW) { return WINDOW->RIGHT - WINDOW->LEFT; }
static inline s16 height(MenuRect8017F358 *WINDOW) { return WINDOW->BOTTOM - WINDOW->TOP; }

static inline void set_rect(s16 *RECT, s16 LEFT, s16 TOP, s16 RIGHT, s16 BOTTOM) {
  RECT[0] = LEFT;
  RECT[1] = TOP;
  RECT[2] = RIGHT;
  RECT[3] = BOTTOM;
}

static inline void set_place(s16 *PLACE, s16 X, s16 Y, s16 Z) {
  PLACE[0] = X;
  PLACE[1] = Y;
  PLACE[2] = Z;
}

#pragma force_active on
// the inner part of the window, and the arrows above and below the number
void BonusExpLayOut(MenuRect8017F358 *WINDOW) {
  set_rect(WINDOW->CLIENT, 3, 5, width(WINDOW) - 3, height(WINDOW) - 5);
  set_place(WINDOW->ARROW_UP, width(WINDOW) >> 2, 0.666666687f * height(WINDOW) - 38.0f, 0);
  set_place(WINDOW->ARROW_DOWN, width(WINDOW) >> 2, 0.666666687f * height(WINDOW) + 28.0f, 0);
}
#pragma pop
