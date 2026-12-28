#include "m2c/m2c_prelude.h"
#include "game/system/pad_record.h"
#include "game/gfx/icon_sheet_class.h"
#include "game/system/game_flags.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/gxcolor.h"
#include "game/proto/Prim2D.h"
#include "game/proto/text_draw.h"
#include "game/proto/icon_sheet.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bases_draw.h"
#pragma cplusplus on
#include "game/bases/string_editor_windows.h"
#include "game/proto/editor_text.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the text the player enters, Menu801D05F0 in string_editor_windows.h

// the strings of the file and those before it, in the original's order. the function itself is stripped
extern "C" {
static void tu_pool_lbl_80287C58(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "SFX_SYS_NAME_WINDOW_MOVE2";
  P[5] = "#X%02X";
  P[6] = "#x";
}

// the last letter the cursor goes to, for a step to the left and one to the right. 11 both
extern s16 EDITOR_LAST_LETTER_LEFT;
extern s16 EDITOR_LAST_LETTER_RIGHT;
}
#define LAST_LETTER_LEFT EDITOR_LAST_LETTER_LEFT
#define LAST_LETTER_RIGHT EDITOR_LAST_LETTER_RIGHT

static inline const s16 &smaller(const s16 &A, const s16 &B) {
  return B < A ? B : A;
}

static inline s16 letter_count(Menu801D05F0 *WINDOW) {
  Char802A28F0 *CELL = WINDOW->CHARS;
  s32 COUNT = 0;
  while (CELL->W != 0) {
    COUNT++;
    CELL++;
  }
  return COUNT;
}

// while an event plays the pad belongs to its script
static inline u8 is_event_running(void) {
  u8 TAKEN = 0;
  if ((lbl_803753B0 & EVENT_SUSPENDED) && !(lbl_803753B0 & EVENT_PLAYER_PAD)) {
    TAKEN = 1;
  }
  return TAKEN;
}

// the cursor goes one letter to the left, WRAPS lets it go on at the end
static inline void step_left(Menu801D05F0 *WINDOW, bool WRAPS) {
  s32 LAST = smaller(letter_count(WINDOW), LAST_LETTER_LEFT);
  s16 OLD = WINDOW->CURSOR;
  if (--WINDOW->CURSOR < 0) {
    WINDOW->CURSOR = WRAPS ? LAST : 0;
  }
  if (OLD != WINDOW->CURSOR) {
    SFXPlay("SFX_SYS_NAME_WINDOW_MOVE2", 100);
  }
}

static inline void step_right(Menu801D05F0 *WINDOW, bool WRAPS) {
  s32 LAST = smaller(letter_count(WINDOW), LAST_LETTER_RIGHT);
  s16 OLD = WINDOW->CURSOR;
  if ((u32)++WINDOW->CURSOR > (u32)LAST) {
    WINDOW->CURSOR = WRAPS ? 0 : LAST;
  }
  if (OLD != WINDOW->CURSOR) {
    SFXPlay("SFX_SYS_NAME_WINDOW_MOVE2", 100);
  }
}

extern "C" {
// the input of the text while the buttons have the pad, V7 of its class: L, R or the c stick move the cursor
void EditorTextInput(Menu801D05F0 *WINDOW) {
  u32 REPEATED;
  u32 PRESSED;

  if (is_event_running()) {
    return;
  }
  REPEATED = PLAYER_PAD->trig;
  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  if (REPEATED & (PAD_C_LEFT | PAD_ANY_LEFT | PAD_KEY_L)) {
    step_left(WINDOW, REPEATED == PRESSED);
  } else if (REPEATED & (PAD_C_RIGHT | PAD_ANY_RIGHT | PAD_KEY_R)) {
    step_right(WINDOW, REPEATED == PRESSED);
  }
}

#pragma force_active on
#pragma push
#pragma use_lmw_stmw on
// the parameters are int, with s32 the third call would lose its sign extension
static inline void line(int X, int Y, int END_X, int END_Y, Menu801D05F0 *WINDOW, GXColor *COLOR) {
  LineDraw((s16)X, (s16)Y, (s16)END_X, (s16)END_Y, WINDOW->DRAW_FLAGS, COLOR);
}

// draws the red frame around the letter with the cursor, V5 of its class. it follows the cursor, half the way each frame
void EditorTextDrawCursor(Menu801D05F0 *WINDOW, BasesListProc *OWNER) {
  s16 TARGET;
  s16 X;
  s16 Y;
  s16 END_X;
  s16 END_Y;
  GXColor COLOR;

  WINDOW->V3(OWNER);
  TARGET = WINDOW->CURSOR * TEXT_LETTER_WIDTH;
  if (WINDOW->ICON != 0) {
    TARGET += TEXT_ICON_WIDTH;
  }
  {
    s32 OLD = WINDOW->CURSOR_X;
    if ((s16)OLD < 0 || WINDOW->CURSOR_Y < 0) {
      WINDOW->CURSOR_X = TARGET;
      WINDOW->CURSOR_Y = 0;
    } else {
      WINDOW->CURSOR_X = (OLD + TARGET + 1) >> 1;
      WINDOW->CURSOR_Y = (WINDOW->CURSOR_Y + 1) >> 1;
    }
  }
  X = WINDOW->CURSOR_X;
  Y = WINDOW->CURSOR_Y;
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(0.1f);
  Gfx2DStateEnd();
  END_X = X + TEXT_LETTER_WIDTH;
  END_Y = Y + TEXT_HEIGHT;
  COLOR.r = 0x9C;
  COLOR.g = 0x2F;
  COLOR.b = 0x12;
  COLOR.a = 0xFF;
  // each edge is two lines thick
  line(X, Y - 1, END_X, Y - 1, WINDOW, &COLOR);
  line(X, END_Y, END_X, END_Y, WINDOW, &COLOR);
  line(X - 1, Y, X - 1, END_Y, WINDOW, &COLOR);
  line(END_X, Y, END_X, END_Y, WINDOW, &COLOR);
  line(X, Y, END_X, Y, WINDOW, &COLOR);
  line(X, END_Y - 1, END_X, END_Y - 1, WINDOW, &COLOR);
  line(X, Y, X, END_Y, WINDOW, &COLOR);
  line(END_X - 1, Y, END_X - 1, END_Y, WINDOW, &COLOR);
}

// draws the frame, the icon and the letters, V4 of its class
void EditorTextDraw(Menu801D05F0 *WINDOW, BasesListProc *OWNER) {
  s16 Y;
  s16 X;
  Char802A28F0 *CELL;
  s32 INDENT;

  WINDOW->V2(OWNER);
  KnottedGreyFrameDraw(0, 0, WINDOW->RIGHT - WINDOW->LEFT, WINDOW->BOTTOM - WINDOW->TOP, 0xFF, 0x10);
  WINDOW->V3(OWNER);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-0.1f);
  Gfx2DStateEnd();
  X = 0;
  Y = (TEXT_HEIGHT - TextLineHeight(-1, 1.0f)) >> 1;
  if (WINDOW->ICON != 0) {
    IconSheetDraw(lbl_802FA7E8, 0, 4, WINDOW->ICON);
    X = TEXT_ICON_WIDTH;
  }
  Gfx2DStateBegin();
  Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0x13);
  Gfx2DStateEnd();
  CELL = WINDOW->CHARS;
  while (CELL->W != 0) {
    INDENT = (TEXT_LETTER_WIDTH - TextLetterWidth((const char *)CELL, -1, 1.0f)) >> 1;
    Gfx2DBeginDraw(6);
    Gfx2DSetTextPosition(X + INDENT, Y);
    Gfx2DSetShadow(1, 2.0f);
    Gfx2DSetText((char *)CELL);
    Gfx2DEndDraw();
    CELL++;
    X += TEXT_LETTER_WIDTH;
  }
}
#pragma pop

// a letter of two bytes, FIRST is the first one of TEXT
static inline u8 is_shift_jis(u32 FIRST, const u8 *TEXT) {
  u8 RESULT;
  if (((FIRST >= 0x81 && FIRST <= 0x9f) || (FIRST >= 0xe0 && FIRST <= 0xfc)) &&
      ((TEXT[1] >= 0x40 && TEXT[1] <= 0x7e) || (TEXT[1] >= 0x80 && TEXT[1] <= 0xfc))) {
    RESULT = 1;
  } else {
    RESULT = 0;
  }
  return RESULT;
}

// puts the letter of a key at the cursor
Char802A28F0 *EditorTextPut(Menu801D05F0 *WINDOW, const u8 *KEY) {
  u8 FIRST = KEY[0];
  Char802A28F0 *CELL = &WINDOW->CHARS[WINDOW->CURSOR];
  CELL->W = 0;
  if (is_shift_jis(FIRST, KEY)) {
    CELL->C[0] = KEY[0];
    CELL->C[1] = KEY[1];
  } else {
    CELL->C[0] = KEY[0];
  }
  return &WINDOW->CHARS[WINDOW->CURSOR];
}

static inline Char802A28F0 *first_cell(Menu801D05F0 *WINDOW) { return WINDOW->CHARS; }

// takes the letter at the cursor out, those behind it move up
Char802A28F0 *EditorTextErase(Menu801D05F0 *WINDOW) {
  s16 COUNT;
  s16 CURSOR;
  u32 i;
  Char802A28F0 *CELL;

  COUNT = 0;
  CELL = WINDOW->CHARS;
  while (CELL->W != 0) {
    COUNT++;
    CELL++;
  }
  CURSOR = WINDOW->CURSOR;
  if ((u32)COUNT == CURSOR) {
    return &WINDOW->CHARS[CURSOR];
  }
  CELL = first_cell(WINDOW) + CURSOR;
  for (i = CURSOR; i < (u32)COUNT; i++, CELL++) {
    CELL[0] = CELL[1];
  }
  return &WINDOW->CHARS[WINDOW->CURSOR];
}

// the cursor goes one letter to the right, which is as far as the end of the text
s16 EditorTextMoveRight(Menu801D05F0 *WINDOW, u8 WRAPS) {
  s32 LAST = smaller(letter_count(WINDOW), LAST_LETTER_RIGHT);
  s16 OLD = WINDOW->CURSOR;
  if ((u32)++WINDOW->CURSOR > (u32)LAST) {
    WINDOW->CURSOR = WRAPS ? 0 : LAST;
  }
  if (OLD != WINDOW->CURSOR) {
    SFXPlay("SFX_SYS_NAME_WINDOW_MOVE2", 100);
  }
  return WINDOW->CURSOR;
}

// the cursor goes one letter to the left
s16 EditorTextMoveLeft(Menu801D05F0 *WINDOW, u8 WRAPS) {
  s32 LAST = smaller(letter_count(WINDOW), LAST_LETTER_LEFT);
  s16 OLD = WINDOW->CURSOR;
  if (--WINDOW->CURSOR < 0) {
    WINDOW->CURSOR = WRAPS ? LAST : 0;
  }
  if (OLD != WINDOW->CURSOR) {
    SFXPlay("SFX_SYS_NAME_WINDOW_MOVE2", 100);
  }
  return WINDOW->CURSOR;
}
#pragma force_active off
}

#ifndef __MWERKS__
void Menu801D05F0::V4(BasesListProc *OWNER) { EditorTextDraw(this, OWNER); }
void Menu801D05F0::V5(BasesListProc *OWNER) { EditorTextDrawCursor(this, OWNER); }
void Menu801D05F0::V7(BasesListProc *) { EditorTextInput(this); }
#endif
