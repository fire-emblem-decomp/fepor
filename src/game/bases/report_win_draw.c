#include "m2c/m2c_prelude.h"
#include "game/float_consts.h"
#include "game/map/game_state.h"
#include "game/unit/unit_record.h"
#include "game/unit/unit_lists.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/proto/text_functions.h"
#include "game/proto/person_get_name.h"
#include "game/proto/map_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/Prim2D.h"
#include "game/proto/text_draw.h"
#include "game/proto/army.h"
#include "game/proto/text_color_get.h"
#include "game/text/text_colors.h"
#include "game/unit/unit_ids.h"
#pragma force_active off
#pragma cplusplus on
#include "game/bases/bases_report_window.h"
#include "game/proto/map_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/menu/window_client_position.h"
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma opt_common_subs off
#pragma opt_strength_reduction off

extern "C" {
extern const f32 lbl_80379AC0;
extern const f32 lbl_80379AC4;
extern const f32 lbl_80379AC8;
extern const f32 lbl_80379ACC;
extern const f32 lbl_80379AD0;
}
#define ROWS_DEPTH lbl_80379AC0
#define NO_SLIDE lbl_80379AC4
#define SLIDE_STEP lbl_80379AC8
#define ONE lbl_80379ACC
#define ARROWS_DEPTH lbl_80379AD0

// where the second column starts, counted from the first
#define NAMES_X 0x80

#define GAIN_COLOR 0x1D
#define LOSS_COLOR 0x1E

// four dashes, for a list without anybody
#define NOBODY (char *)"\x81\x7c\x81\x7c\x81\x7c\x81\x7c"

#ifdef __MWERKS__
#define CLIP_TO(RECT) Gfx2DStateSetCall((Gfx2DStateCall)Gfx2DCallSetClip, RECT)
#else
#define CLIP_TO(RECT) port_gfx2d_clip(RECT)
#endif

// a text of the row at ROW_Y when that shows
static inline void draw_row_text(Ctor801D6884 *WINDOW, s16 X, s32 ROW_Y, s16 INDENT, s32 COLOR, char *TEXT) {
  s16 Y = ROW_Y;
  if (WINDOW->is_visible(Y)) TextQueue(X, Y + INDENT, COLOR, TEXT);
}

static inline void draw_row_message(Ctor801D6884 *WINDOW, s16 X, s32 ROW_Y, s16 INDENT, s32 COLOR, char *KEY) {
  s16 Y = ROW_Y;
  if (WINDOW->is_visible(Y)) TextQueue(X, Y + INDENT, COLOR, MessageGet(KEY));
}

static inline void draw_row_line(Ctor801D6884 *WINDOW, s32 ROW_Y, s16 INDENT, s16 HEIGHT) {
  s16 Y = ROW_Y;
  if (WINDOW->is_visible(Y)) WINDOW->draw_line(Y + INDENT + HEIGHT);
}

// the strings that belong to other files, in the original's order. the function itself is stripped
extern "C" void ReportWinDraw_pad(const char **P) {
  P[0] = "\x82\xc8\x82\xb5";
  P[1] = "\x83\x76\x83\x8c\x83\x43\x83\x84\x81\x5b";
  P[2] = "\x82\x62\x82\x6f";
  P[3] = "-";
  P[4] = "C";
  P[5] = "B";
  P[6] = "A";
}

static inline void set_rect(Rect16 *RECT, s16 LEFT, s16 TOP, s16 RIGHT, s16 BOTTOM) {
  RECT->x0 = LEFT;
  RECT->y0 = TOP;
  RECT->x1 = RIGHT;
  RECT->y1 = BOTTOM;
}

// a text leaves another state than the next one needs
#define RESET_STATE() \
  Gfx2DStateBegin(); \
  Gfx2DStateTexture((Gfx2DWords8 *)NULL, WINDOW->DRAW_FLAGS | 3); \
  Gfx2DStateEnd()

// a row with a label, a number and its unit, and a line below
#define DRAW_NUMBER_ROW(ROW_Y, LABEL, UNIT_NAME, COLOR, NUMBER) \
  THIS_Y = ROW_Y; \
  if (WINDOW->is_visible(THIS_Y)) { \
    TextQueue(X, TEXT_Y = THIS_Y + INDENT, TEXT_LABEL, MessageGet(LABEL)); \
    TextQueue(NUMBER_X, TEXT_Y, TEXT_LABEL, " %s", MessageGet(UNIT_NAME)); \
    Gfx2DBeginDraw(6); \
    Gfx2DSetGXColor(*TextColorGet(COLOR)); \
    Gfx2DSetNumber(NUMBER_X, TEXT_Y, 0, 0, NUMBER); \
    Gfx2DEndDraw(); \
    WINDOW->draw_line(TEXT_HEIGHT + TEXT_Y); \
    RESET_STATE(); \
  }

// adds a name to a list, with a comma before it, and goes on with the next unit. a name that doesn't fit begins the next row,
// below a line
#define DRAW_NAME(PERSON, WIDTH, NAME_X, COMMA_X, COMMA_Y, NAME_Y, ANYBODY, DRAW, NEXT_ROW) \
  ANYBODY = 1; \
  WIDTH = TextWidth((char *)PersonGetName(PERSON), -1, ONE); \
  if (NAME_X + WIDTH + COMMA_WIDTH > LIST_WIDTH) goto NEXT_ROW; \
DRAW: \
  if (COMMA_X) { \
    draw_row_message(WINDOW, COMMA_X, COMMA_Y, INDENT, TEXT_BLACK, COMMA); \
  } \
  if (WINDOW->is_visible(Y)) TextQueue(LIST_X + NAME_X, NAME_Y, TEXT_BLACK, (char *)PersonGetName(PERSON)); \
  COMMA_Y = Y; \
  COMMA_X = LIST_X + NAME_X + WIDTH; \
  NAME_X += WIDTH + COMMA_WIDTH; \
  continue; \
NEXT_ROW: \
  if (WINDOW->is_visible(Y)) WINDOW->draw_line(TEXT_HEIGHT + NAME_Y); \
  RESET_STATE(); \
  NAME_X = NAMES_X; \
  NAME_Y += REPORT_ROW_HEIGHT; \
  Y += REPORT_ROW_HEIGHT; \
  goto DRAW

// draws the rows of the report and moves them, V4 of its class
extern "C" void ReportWinDraw(Ctor801D6884 *WINDOW, BasesListProc *OWNER) {
  u8 FACTIONS[8];
  s16 Y;
  s16 COMMA_WIDTH;
  s16 INDENT;
  s16 TEXT_HEIGHT;
  char *COMMA;
  s16 LIST_WIDTH;
  s16 NUMBER_X;
  s16 X;
  s16 JOINED_X;
  s16 JOINED_COMMA_X;
  s32 i;
  s16 JOINED_WIDTH;
  Unit802BB9C4 *JOINED;
  s16 JOINED_COMMA_Y;
  u8 ANYBODY_JOINED;
  s32 JOINED_Y;
  s32 TEXT_Y;
  s16 THIS_Y;
  s32 HEAD_Y;
  s16 LIST_X;
  s16 FALLEN_X;
  s16 FALLEN_COMMA_X;
  s16 FALLEN_COMMA_Y;
  u8 ANYBODY_FELL;
  Unit802BB9C4 *FALLEN;
  s16 FALLEN_WIDTH;
  Unit802BB9C4 *NEXT;
  s32 FALLEN_Y;
  s32 END_Y;
  s16 TOP;
  s16 MOVED;
  f32 SLIDE;
  f32 STOP;

  WINDOW->draw_frame(OWNER);
  WINDOW->V3(OWNER);
  set_rect(&WINDOW->CLIP, 0, 0, WINDOW->width(), WINDOW->height());
  window_client_point(WINDOW, (Pt8014071C *)&WINDOW->CLIP.x0);
  window_client_point(WINDOW, (Pt8014071C *)&WINDOW->CLIP.x1);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(ROWS_DEPTH);
  Gfx2DStateTexture((Gfx2DWords8 *)NULL, WINDOW->DRAW_FLAGS | 3);
  CLIP_TO(&WINDOW->CLIP);
  Gfx2DStateEnd();

  COMMA = (char *)", ";
  // a step to another row takes four frames
  MOVED = 0;
  SLIDE = WINDOW->SLIDE;
  STOP = NO_SLIDE;
  if (SLIDE < STOP) {
    SLIDE = SLIDE + SLIDE_STEP;
    WINDOW->SLIDE = SLIDE;
    if (SLIDE >= -__float_epsilon[0]) {
      WINDOW->SLIDE = STOP;
      WINDOW->SCROLL -= REPORT_ROW_HEIGHT;
    } else {
      MOVED = -((s32)WINDOW->SLIDE + REPORT_ROW_HEIGHT);
    }
  } else if (SLIDE > STOP) {
    SLIDE = SLIDE - SLIDE_STEP;
    WINDOW->SLIDE = SLIDE;
    if (SLIDE <= __float_epsilon[0]) {
      WINDOW->SLIDE = STOP;
      WINDOW->SCROLL += REPORT_ROW_HEIGHT;
    } else {
      MOVED = REPORT_ROW_HEIGHT - (s32)WINDOW->SLIDE;
    }
  }
  X = (s16)WINDOW->TEXT_X;
  TOP = WINDOW->SCROLL + MOVED;
  Y = TOP + WINDOW->TEXT_Y;
  TEXT_HEIGHT = TextLineHeight(-1, ONE);
  INDENT = (REPORT_ROW_HEIGHT - TEXT_HEIGHT) >> 1;
  NUMBER_X = (s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) - WINDOW->TEXT_X - TextWidth(MessageGet("MESS_SHOPINFO_GOLD"), -1, ONE) - TextLetterWidth(" ", -1, ONE);
  LIST_WIDTH = WINDOW->width() - WINDOW->TEXT_X;
  COMMA_WIDTH = TextWidth(COMMA, -1, ONE);

  DRAW_NUMBER_ROW(Y, "MESS_REPO_PROFIT", "MESS_SHOPINFO_GOLD", GAIN_COLOR, lbl_8033A708.REPO_PROFIT)
  DRAW_NUMBER_ROW(Y + REPORT_ROW_HEIGHT, "MESS_REPO_LOSS", "MESS_SHOPINFO_GOLD", LOSS_COLOR, lbl_8033A708.REPO_LOSS)
  DRAW_NUMBER_ROW(Y + 2 * REPORT_ROW_HEIGHT, "MESS_REPO_MONEY", "MESS_SHOPINFO_GOLD", TEXT_BLACK, lbl_8033A708.GOLD)
  DRAW_NUMBER_ROW(Y + 3 * REPORT_ROW_HEIGHT, "MESS_REPO_EXP", "MESS_SHOPINFO_BEXP", GAIN_COLOR, lbl_8033A708.REPO_EXP)
  DRAW_NUMBER_ROW(Y + 4 * REPORT_ROW_HEIGHT, "MESS_REPO_SCORE", "MESS_SHOPINFO_BEXP", GAIN_COLOR, lbl_8033A708.REPO_SCORE)

  // who won the most battles
  THIS_Y = Y + 5 * REPORT_ROW_HEIGHT;
  if (WINDOW->is_visible(THIS_Y)) {
    TextQueue(X, TEXT_Y = THIS_Y + INDENT, TEXT_LABEL, MessageGet("MESS_REPO_MVP"));
    if (BMGetMostWins(&lbl_8033A708)) {
      TextQueue(X + NAMES_X, TEXT_Y, TEXT_BLACK, (char *)PersonGetName(BMGetMostWins(&lbl_8033A708)->PERSON));
    } else {
      TextQueue(X + NAMES_X, TEXT_Y, TEXT_LABEL, NOBODY);
    }
    WINDOW->draw_line(TEXT_HEIGHT + TEXT_Y);
    RESET_STATE();
  }

  // who joined
  Y += 6 * REPORT_ROW_HEIGHT;
  HEAD_Y = Y;
  if (WINDOW->is_visible(HEAD_Y)) {
    TextQueue(X, TEXT_Y = HEAD_Y + INDENT, TEXT_LABEL, MessageGet("MESS_REPO_JOIN"));
    WINDOW->draw_line(TEXT_HEIGHT + TEXT_Y);
  }
  RESET_STATE();
  JOINED_X = NAMES_X;
  JOINED_COMMA_X = 0;
  JOINED_COMMA_Y = 0;
  ANYBODY_JOINED = 0;
  FactionMaskSet(1, 0, 0, 0, 0, 1, 1, 0, FACTIONS);
  JOINED_Y = HEAD_Y + INDENT;
  LIST_X = (s16)X;
  for (i = 1; i <= 0x9F; i++) {
    if ((u8)i) JOINED = &lbl_802BB9C4[(u8)i - 1]; else JOINED = 0;
    if (JOINED->PERSON != 0 && FACTIONS[JOINED->GROUP->FACTION] && (JOINED->FLAGS & UNIT_JOINED)) {
      DRAW_NAME(JOINED->PERSON, JOINED_WIDTH, JOINED_X, JOINED_COMMA_X, JOINED_COMMA_Y, JOINED_Y, ANYBODY_JOINED, DRAW_JOINED, NEXT_JOINED_ROW);
    }
  }
  if (!ANYBODY_JOINED) {
    draw_row_text(WINDOW, LIST_X + NAMES_X, Y, INDENT, TEXT_LABEL, NOBODY);
  }
  draw_row_line(WINDOW, Y, INDENT, TEXT_HEIGHT);
  Y += REPORT_ROW_HEIGHT;
  RESET_STATE();

  // who fell
  HEAD_Y = Y;
  if (WINDOW->is_visible(HEAD_Y)) {
    TextQueue(X, TEXT_Y = HEAD_Y + INDENT, TEXT_LABEL, MessageGet("MESS_REPO_DEAD"));
    WINDOW->draw_line(TEXT_HEIGHT + TEXT_Y);
  }
  RESET_STATE();
  FALLEN_Y = HEAD_Y + INDENT;
  FALLEN_X = NAMES_X;
  FALLEN_COMMA_X = 0;
  FALLEN_COMMA_Y = 0;
  ANYBODY_FELL = 0;
  for (FALLEN = (Unit802BB9C4 *)lbl_802D4744[FACTION_DEAD].first; FALLEN != 0; FALLEN = NEXT) {
    NEXT = FALLEN->NEXT;
    if (FALLEN->FLAGS & UNIT_FELL) {
      DRAW_NAME(FALLEN->PERSON, FALLEN_WIDTH, FALLEN_X, FALLEN_COMMA_X, FALLEN_COMMA_Y, FALLEN_Y, ANYBODY_FELL, DRAW_FALLEN, NEXT_FALLEN_ROW);
    }
  }
  if (!ANYBODY_FELL) {
    draw_row_text(WINDOW, LIST_X + NAMES_X, Y, INDENT, TEXT_LABEL, NOBODY);
  }
  {
    s32 LAST_Y = Y;
    END_Y = LAST_Y + REPORT_ROW_HEIGHT;
    u8 VISIBLE = 0;
    if ((s16)END_Y > 0 && LAST_Y < WINDOW->height()) VISIBLE = 1;
    if (VISIBLE) WINDOW->draw_line(LAST_Y + INDENT + TEXT_HEIGHT);
  }
  RESET_STATE();

  // the arrows, each while there are rows on its side
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(ARROWS_DEPTH);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
  {
    s16 FIRST_Y = TOP + WINDOW->TEXT_Y;
    s16 FIRST_END_Y = FIRST_Y + REPORT_ROW_HEIGHT;
    WINDOW->UP_ARROW.SHOWN = FIRST_Y < 0 || FIRST_END_Y >= WINDOW->height();
  }
  WINDOW->UP_ARROW.draw_arrow(WINDOW->DRAW_FLAGS);
  {
    s16 LAST_Y = Y;
    s16 LAST_END_Y = END_Y;
    WINDOW->DOWN_ARROW.SHOWN = LAST_Y < 0 || LAST_END_Y >= WINDOW->height();
  }
  WINDOW->DOWN_ARROW.draw_arrow(WINDOW->DRAW_FLAGS);
}

#ifndef __MWERKS__
void Ctor801D6884::V4(BasesListProc *OWNER) { ReportWinDraw(this, OWNER); }
#endif
