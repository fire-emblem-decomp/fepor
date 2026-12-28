#include "m2c/m2c_prelude.h"
#include "game/float_consts.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/gxcolor.h"
#include "game/proto/Prim2D.h"
#include "game/proto/text_draw.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bases_draw.h"
#pragma cplusplus on
#include "game/bases/bases_keyboard_window.h"
#include "game/bases/bases_work.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/bases_functions.h"
#include "game/proto/keyboard.h"
#include "game/menu/window_client_position.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the keyboard on which the player enters a text, Ctor801D00F4 in bases_keyboard_window.h. text_editor.c has the screen around it

// the strings of the file and those before it, in the original's order. the function itself is stripped
static void tu_pool_lbl_80287B00(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "SFX_SYS_NAME_WINDOW_MOVE2";
  P[5] = "MH_BCHAR";
}

// two keys of the table that aren't keys: the gap between the two halves, and the end of a row
#define KEY_GAP '\t'
#define KEY_ROW_END '\n'

// the key with the cursor is one and a half times as big
#define SELECTED_SCALE 1.5f

// the frame around it
#define CURSOR_SIZE 0x30

// from the edge of the window to the keys
#define MARGIN 0x10

extern "C" {
// how much of a row it slides in a frame, 0.25
extern const f32 lbl_803798D4;
#define SLIDE_STEP lbl_803798D4
extern s16 KEYBOARD_MOST_ROWS;
#define MOST_ROWS KEYBOARD_MOST_ROWS
// the arrows and the window take these by reference: 1 and 0
extern const f32 lbl_803798CC;
extern const f32 lbl_803798D0;
#define ONE lbl_803798CC
#define NONE lbl_803798D0
}

static inline char *selected_key(const Ctor801D00F4 *KEYBOARD) {
  return KeyboardKeyAt(KEYBOARD->KEY_SET, KEYBOARD->COLUMN, KEYBOARD->ROW);
}

// while an event plays the pad belongs to its script
static inline u8 is_event_running(void) {
  u8 TAKEN = 0;
  if ((lbl_803753B0 & EVENT_SUSPENDED) && !(lbl_803753B0 & EVENT_PLAYER_PAD)) {
    TAKEN = 1;
  }
  return TAKEN;
}

static inline V8029C298 *window_on_top(const BasesListProc *OWNER) {
  if (OWNER->W.LIST.COUNT != 0) {
    return (V8029C298 *)((LinkPtr *)OWNER->W.LIST.END.PREV)->VAL;
  }
  return 0;
}

#pragma use_lmw_stmw on
extern "C" {
#pragma push
#pragma opt_common_subs off
// the input of the keyboard, V6 of its class: the cursor goes from key to key. a press at an edge goes on at the other one, a
// held direction stops there. where there is no key it goes on in the same direction
void KeyboardWinInput(Ctor801D00F4 *KEYBOARD) {
  u32 REPEATED;
  u32 PRESSED;
  s16 OLD_COLUMN;
  s16 OLD_ROW;
  s16 OLD_TOP;
  u32 HELD;

  if (is_event_running()) {
    return;
  }
  OLD_COLUMN = KEYBOARD->COLUMN;
  REPEATED = PLAYER_PAD->trig;
  HELD = PLAYER_PAD->held;
  OLD_ROW = KEYBOARD->ROW;
  OLD_TOP = KEYBOARD->TOP_ROW;
  PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
  if (REPEATED & PAD_ANY_LEFT) {
    s8 DONE;
    s8 STEP;
    if (--KEYBOARD->COLUMN < 0) {
      KEYBOARD->COLUMN = (PRESSED == REPEATED) ? KEYBOARD->V13() - 1 : ++KEYBOARD->COLUMN;
    }
    DONE = 0;
    STEP = -1;
    while (!DONE) {
      switch (*selected_key(KEYBOARD)) {
      case KEY_GAP:
        break;
      case KEY_ROW_END:
        if (PRESSED == REPEATED) {
          KEYBOARD->COLUMN = KEYBOARD->V13() - STEP - 1;
        } else {
          STEP *= -1;
        }
        break;
      default:
        DONE = 1;
        break;
      }
      KEYBOARD->COLUMN += (DONE == 0) ? STEP : 0;
    }
  } else if (REPEATED & PAD_ANY_RIGHT) {
    s8 DONE;
    s8 STEP;
    if (++KEYBOARD->COLUMN >= KEYBOARD->V13()) {
      KEYBOARD->COLUMN = (PRESSED == REPEATED) ? 0 : --KEYBOARD->COLUMN;
    }
    DONE = 0;
    STEP = 1;
    while (!DONE) {
      switch (*selected_key(KEYBOARD)) {
      case KEY_GAP:
        break;
      case KEY_ROW_END:
        if (PRESSED == REPEATED) {
          KEYBOARD->COLUMN = -STEP;
        } else {
          STEP *= -1;
        }
        break;
      default:
        DONE = 1;
        break;
      }
      KEYBOARD->COLUMN += (DONE == 0) ? STEP : 0;
    }
  }
  if (REPEATED & PAD_ANY_UP) {
    s32 ROW = KEYBOARD->ROW;
    if (ROW == 0) {
      if (REPEATED == PRESSED) {
        KEYBOARD->ROW = KEYBOARD->V14() - 1;
        KEYBOARD->TOP_ROW = (KEYBOARD->V12() < KEYBOARD->V14()) ? KEYBOARD->V14() - KEYBOARD->V12() : 0;
      }
    } else {
      s16 NEXT;
      KEYBOARD->ROW = ROW - 1;
      NEXT = KEYBOARD->ROW;
      if (NEXT > 0 && NEXT - KEYBOARD->TOP_ROW == 0) {
        KEYBOARD->TOP_ROW = KEYBOARD->TOP_ROW - 1;
        KEYBOARD->SLIDE = -KEYBOARD->V10();
      }
    }
  } else if (REPEATED & PAD_ANY_DOWN) {
    if (KEYBOARD->V14() - 1 == KEYBOARD->ROW) {
      if (REPEATED == PRESSED) {
        KEYBOARD->TOP_ROW = 0;
        KEYBOARD->ROW = 0;
      }
    } else {
      KEYBOARD->ROW = KEYBOARD->ROW + 1;
      if (KEYBOARD->ROW < KEYBOARD->V14() - 1) {
        if (KEYBOARD->ROW - KEYBOARD->TOP_ROW == KEYBOARD->V12() - 1) {
          KEYBOARD->TOP_ROW = KEYBOARD->TOP_ROW + 1;
          KEYBOARD->SLIDE = KEYBOARD->V10();
        }
      }
    }
  }

  // the new row may have no key there
  {
    s8 DONE;
    s8 STEP;
    DONE = 0;
    STEP = -1;
    while (!DONE) {
      switch (*selected_key(KEYBOARD)) {
      case KEY_GAP:
        break;
      case KEY_ROW_END:
        STEP *= -1;
        break;
      default:
        DONE = 1;
        break;
      }
      KEYBOARD->COLUMN += (DONE == 0) ? STEP : 0;
    }
  }
  if (OLD_COLUMN != KEYBOARD->COLUMN || OLD_ROW != KEYBOARD->ROW || OLD_TOP != KEYBOARD->TOP_ROW) {
    SFXPlay("SFX_SYS_NAME_WINDOW_MOVE2", 100);
  }
}
#pragma pop
}

// a frame of one pixel, OUTSIDE says how far out it is
static inline void draw_frame(Ctor801D00F4 *KEYBOARD, s16 LEFT, s16 TOP, s32 RIGHT, s32 BOTTOM, s32 OUTSIDE, GXColor *COLOR) {
  LineDraw(LEFT, TOP - OUTSIDE, RIGHT, TOP - OUTSIDE, KEYBOARD->DRAW_FLAGS, COLOR);
  LineDraw(LEFT, BOTTOM - (1 - OUTSIDE), RIGHT, BOTTOM - (1 - OUTSIDE), KEYBOARD->DRAW_FLAGS, COLOR);
  LineDraw(LEFT - OUTSIDE, TOP, LEFT - OUTSIDE, BOTTOM, KEYBOARD->DRAW_FLAGS, COLOR);
  LineDraw(RIGHT - (1 - OUTSIDE), TOP, RIGHT - (1 - OUTSIDE), BOTTOM, KEYBOARD->DRAW_FLAGS, COLOR);
}

extern "C" {
// draws the cursor, which goes half of the way to its key in every frame. V5 of its class
void KeyboardWinDrawCursor(Ctor801D00F4 *KEYBOARD, BasesListProc *OWNER) {
  bool HAS_INPUT;
  s16 COLUMN;
  s16 ROW;
  s16 WIDTH;
  s16 HEIGHT;
  s16 TARGET_X;
  s16 TARGET_Y;
  s16 X;
  s16 Y;
  s16 RIGHT;
  s16 TOP;
  s16 LEFT;
  s16 BOTTOM;
  GXColor COLOR;

  KEYBOARD->V3(OWNER);
  COLUMN = KEYBOARD->COLUMN;
  ROW = KEYBOARD->ROW - KEYBOARD->V11();
  WIDTH = KEYBOARD->V9();
  HEIGHT = KEYBOARD->V10();
  TARGET_X = COLUMN * WIDTH;
  TARGET_Y = ROW * HEIGHT;
  if (KEYBOARD->CURSOR.X == -1 && KEYBOARD->CURSOR.Y == -1) {
    KEYBOARD->CURSOR.X = TARGET_X;
    KEYBOARD->CURSOR.Y = TARGET_Y;
  } else {
    KEYBOARD->CURSOR.X = (KEYBOARD->CURSOR.X + TARGET_X + 1) >> 1;
    KEYBOARD->CURSOR.Y = (KEYBOARD->CURSOR.Y + TARGET_Y + 1) >> 1;
  }
  X = KEYBOARD->CURSOR.X;
  Y = KEYBOARD->CURSOR.Y;
  HAS_INPUT = window_on_top(OWNER) == KEYBOARD;
  if (HAS_INPUT) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(-2.0f);
    Gfx2DStateEnd();
    LEFT = X + ((WIDTH - CURSOR_SIZE) >> 1);
    TOP = Y + ((HEIGHT - CURSOR_SIZE) >> 1);
    RIGHT = LEFT + CURSOR_SIZE;
    BOTTOM = TOP + CURSOR_SIZE;
    COLOR.r = 0x9C;
    COLOR.g = 0x2F;
    COLOR.b = 0x12;
    COLOR.a = HAS_INPUT ? 0xFF : 0x80;
    draw_frame(KEYBOARD, LEFT, TOP, RIGHT, BOTTOM, 1, &COLOR);
    draw_frame(KEYBOARD, LEFT, TOP, RIGHT, BOTTOM, 0, &COLOR);
  }
}
}

static inline void set_clip(Ctor801D00F4 *KEYBOARD, s16 WIDTH, s16 HEIGHT) {
  KEYBOARD->CLIP_START.X = 0;
  KEYBOARD->CLIP_START.Y = 0;
  KEYBOARD->CLIP_END.X = WIDTH;
  KEYBOARD->CLIP_END.Y = HEIGHT;
}

// between begin and end of a drawing state
static inline void clip_to_content(Ctor801D00F4 *KEYBOARD) {
#ifdef __MWERKS__
  Gfx2DStateSetCall((Gfx2DStateCall)Gfx2DCallSetClip, &KEYBOARD->CLIP_START);
#else
  port_gfx2d_clip(&KEYBOARD->CLIP_START);
#endif
}

static inline char *key_at(s32 KEY_SET, s16 COLUMN, s16 ROW) {
  return KeyboardKeyAt(KEY_SET, COLUMN, ROW);
}

static inline s32 sign(s16 VALUE) {
  if (VALUE < 0) {
    return -1;
  }
  return VALUE > 0;
}

// draws the key in the row i below the first one shown and in the column j, in the middle of its place
static inline void draw_key(Ctor801D00F4 *KEYBOARD, s16 i, s16 j, s16 ROW_Y, bool HAS_INPUT, char **KEY) {
  f32 SHIFT_X;
  f32 SHIFT_Y;
  u8 IS_SELECTED;
  f32 SCALE;
  s16 TEXT_X;
  s16 X;

  IS_SELECTED = 0;
  if (HAS_INPUT && j == KEYBOARD->COLUMN && KEYBOARD->ROW == i + KEYBOARD->V11()) {
    IS_SELECTED = 1;
  }
  if (IS_SELECTED) {
    SCALE = SELECTED_SCALE;
  } else {
    SCALE = 1.0f;
  }
  s32 KEY_SET = KEYBOARD->KEY_SET;
  *KEY = key_at(KEY_SET, j, i + KEYBOARD->V11());
  if ((s32)**KEY == KEY_GAP) {
    return;
  }
  TEXT_X = (KEYBOARD->V9() - TextLetterWidth(*KEY, -1, 1.0f)) >> 1;
  X = TEXT_X + j * KEYBOARD->V9();
  SHIFT_X = 0.0f;
  SHIFT_Y = SHIFT_X;
  // a bigger letter grows to all sides
  if (IS_SELECTED) {
    SHIFT_X = 0.5f * (TextWidth(*KEY, -1, 1.0f) - TextWidth(*KEY, -1, SCALE));
    SHIFT_Y = 0.5f * (TextLineHeight(-1, 1.0f) - TextLineHeight(-1, SCALE));
  }
  TextQueueStyled(X + SHIFT_X, ROW_Y + SHIFT_Y, 1, 0, 0, *KEY, SCALE, 0.0f);
}

extern "C" {
// draws the keys and the arrows. a row takes four frames to slide away, and while it does one more is drawn at that end. V4 of its class
void KeyboardWinDraw(Ctor801D00F4 *KEYBOARD, BasesListProc *OWNER) {
  bool HAS_INPUT;
  s16 SLIDE;
  int SLIDE_Y;
  s32 ROW;
  s16 TEXT_Y;
  s16 i;
  s16 DIRECTION;
  s16 END;
  s16 ROW_Y;
  s16 j;
  f32 LEFT_TO_GO;
  char *KEY;

  KEYBOARD->V17(OWNER);
  KEYBOARD->V3(OWNER);
  set_clip(KEYBOARD, KEYBOARD->CLIENT_RIGHT - KEYBOARD->CLIENT_LEFT, KEYBOARD->CLIENT_BOTTOM - KEYBOARD->CLIENT_TOP);
  window_client_point(KEYBOARD, &KEYBOARD->CLIP_START);
  window_client_point(KEYBOARD, &KEYBOARD->CLIP_END);
  Gfx2DStateBegin();
  clip_to_content(KEYBOARD);
  Gfx2DStateTexture(0, KEYBOARD->DRAW_FLAGS | 3);
  Gfx2DStateEnd();
  TEXT_Y = (KEYBOARD->V10() - TextLineHeight(-1, 1.0f)) >> 1;
  LEFT_TO_GO = KEYBOARD->SLIDE;
  SLIDE = LEFT_TO_GO;
  if (LEFT_TO_GO < 0.0f) {
    s32 HEIGHT = KEYBOARD->V10();
    LEFT_TO_GO = HEIGHT * SLIDE_STEP + KEYBOARD->SLIDE;
    KEYBOARD->SLIDE = LEFT_TO_GO;
    if (LEFT_TO_GO >= -__float_epsilon[0]) {
      KEYBOARD->SLIDE = 0.0f;
    }
  } else if (LEFT_TO_GO > 0.0f) {
    s32 HEIGHT = KEYBOARD->V10();
    LEFT_TO_GO = KEYBOARD->SLIDE - HEIGHT * SLIDE_STEP;
    KEYBOARD->SLIDE = LEFT_TO_GO;
    if (LEFT_TO_GO <= __float_epsilon[0]) {
      KEYBOARD->SLIDE = 0.0f;
    }
  }
  DIRECTION = sign(SLIDE);
  HAS_INPUT = window_on_top(OWNER) == KEYBOARD;
  i = DIRECTION > 0 ? -1 : 0;
  END = DIRECTION < 0 ? KEYBOARD->V12() + 1 : KEYBOARD->V12();
  SLIDE_Y = SLIDE;
  for (; i < END; i++) {
    if (KEYBOARD->V11() + (ROW = i) < 0 || KEYBOARD->V14() < ROW + KEYBOARD->V11()) {
      continue;
    }
    ROW_Y = TEXT_Y + (s16)ROW * KEYBOARD->V10() + SLIDE_Y;
    for (j = 0; j < KEYBOARD->V13(); j++) {
      draw_key(KEYBOARD, ROW, j, ROW_Y, HAS_INPUT, &KEY);
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
  KEYBOARD->UP_ARROW.SHOWN = KEYBOARD->V11() > 0;
  KEYBOARD->DOWN_ARROW.SHOWN = KEYBOARD->V11() < KEYBOARD->V14() - KEYBOARD->V12();
  KEYBOARD->UP_ARROW.draw_arrow(0x10);
  KEYBOARD->DOWN_ARROW.draw_arrow(0x10);
}

// V17 of its class
void KeyboardWinDrawFrame(Ctor801D00F4 *KEYBOARD, BasesListProc *OWNER) {
  KEYBOARD->V2(OWNER);
}

// the letter under the cursor
char *KeyboardWinGetKey(const Ctor801D00F4 *KEYBOARD) {
  return selected_key(KEYBOARD);
}

// where the help window points to, on the screen. V16 of its class
void KeyboardWinHelpPosition(Pos__10 *PLACE, const Ctor801D00F4 *KEYBOARD) {
  s16 COLUMN = KEYBOARD->COLUMN;
  s16 ROW = KEYBOARD->ROW - KEYBOARD->V11();
  s16 WIDTH = KEYBOARD->V9();
  s16 HEIGHT = KEYBOARD->V10();

  window_client_position_out(PLACE, KEYBOARD, COLUMN * WIDTH, ROW * HEIGHT);
}

// the message of the help window. V15 of its class
char *KeyboardWinHelpText(void) {
  return "MH_BCHAR";
}
}

static inline const s16 &smaller(const s16 &A, const s16 &B) {
  return A < B ? A : B;
}

extern "C" {
// takes the size from the table of keys and lays the window out, with the arrows in the middle of its edges. V8 of its class
void KeyboardWinLayout(Ctor801D00F4 *KEYBOARD) {
  s16 ROWS;
  s16 WIDTH;
  s16 HEIGHT;
  s32 COLUMNS;

  ROWS = KeyboardRows(KEYBOARD->KEY_SET);
  COLUMNS = KeyboardColumns(KEYBOARD->KEY_SET);
  KEYBOARD->ROWS = ROWS;
  KEYBOARD->SHOWN_ROWS = smaller(ROWS, MOST_ROWS);
  KEYBOARD->COLUMNS = COLUMNS;
  WIDTH = KEYBOARD->COLUMNS * KEYBOARD->V9() + 2 * MARGIN;
  HEIGHT = KEYBOARD->SHOWN_ROWS * KEYBOARD->V10() + 2 * MARGIN;
  KEYBOARD->RIGHT = KEYBOARD->LEFT + WIDTH;
  KEYBOARD->BOTTOM = KEYBOARD->TOP + HEIGHT;
  KEYBOARD->CLIENT_LEFT = MARGIN;
  KEYBOARD->CLIENT_TOP = MARGIN;
  KEYBOARD->CLIENT_RIGHT = WIDTH - MARGIN;
  KEYBOARD->CLIENT_BOTTOM = HEIGHT - MARGIN;
  KEYBOARD->UP_ARROW.set_position((s16)(KEYBOARD->CLIENT_RIGHT - KEYBOARD->CLIENT_LEFT) >> 1, 0, 0);
  KEYBOARD->DOWN_ARROW.set_position((s16)(KEYBOARD->CLIENT_RIGHT - KEYBOARD->CLIENT_LEFT) >> 1, KEYBOARD->CLIENT_BOTTOM - KEYBOARD->CLIENT_TOP, 0);
  KEYBOARD->UP_ARROW.DEPTH = -1.0f;
  KEYBOARD->DOWN_ARROW.DEPTH = -1.0f;
}
}

#ifndef __MWERKS__
Ctor801D00F4::~Ctor801D00F4() {}
void Ctor801D00F4::V4(BasesListProc *OWNER) { KeyboardWinDraw(this, OWNER); }
void Ctor801D00F4::V5(BasesListProc *OWNER) { KeyboardWinDrawCursor(this, OWNER); }
void Ctor801D00F4::V6() { KeyboardWinInput(this); }
void Ctor801D00F4::V8() { KeyboardWinLayout(this); }
s16 Ctor801D00F4::V9() const { return KeyboardWinKeyWidth(); }
s16 Ctor801D00F4::V10() const { return KeyboardWinKeyHeight(); }
s16 Ctor801D00F4::V11() const { return TOP_ROW; }
s16 Ctor801D00F4::V12() const { return SHOWN_ROWS; }
s16 Ctor801D00F4::V13() const { return COLUMNS; }
s16 Ctor801D00F4::V14() const { return ROWS; }
char *Ctor801D00F4::V15() { return KeyboardWinHelpText(); }
Pos__10 Ctor801D00F4::V16() const {
  Pos__10 PLACE;
  KeyboardWinHelpPosition(&PLACE, this);
  return PLACE;
}
void Ctor801D00F4::V17(BasesListProc *OWNER) { KeyboardWinDrawFrame(this, OWNER); }
#endif

#pragma force_active on
Ctor801D00F4::Ctor801D00F4(s16 X, s16 Y, s16 LAYER, s32 KEYS)
  : V8029C298(X, Y, 0, 0, LAYER, ONE), KEY_SET(KEYS), ROWS(0), SHOWN_ROWS(0), COLUMNS(0), TOP_ROW(0), COLUMN(0), ROW(0),
    CURSOR(-1, -1), SLIDE(NONE), UP_ARROW(2, ONE, NONE), DOWN_ARROW(3, ONE, NONE) {
  V8();
}
#pragma force_active off
