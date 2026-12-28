#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/menu/unit_status_display.h"
#include "game/menu/unit_status_strings.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/menu_functions.h"
#include "game/system/ease_types.h"
#include "game/map/game_state.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_stats.h"
#pragma force_active off
#pragma use_lmw_stmw on

// the frames of the pulse around today's mark, and whether it has started
extern u32 lbl_8037579C;
extern s8 lbl_803757A0;
// 1.0 as a double
extern const f64 lbl_80377838;

#define TURNS_SHOWN 40
#define TURN_NOW 20
#define TURN_WIDTH 6

// a straight line
static inline void draw_line(f32 X, f32 Y, f32 END_X, f32 END_Y, GXColor COLOR) {
  use_plain();
  Gfx2DBeginDraw(4);
  Gfx2DSetRect(X, Y, END_X - X, END_Y - Y);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, COLOR.a);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

// the diamond with its middle at X and Y: the mark of this turn, and its pulse
static inline void draw_mark(f32 X, f32 Y, u16 WIDTH, u16 HEIGHT) {
  Y -= HEIGHT / 2;
  X -= WIDTH / 2;
  draw_picture(X, Y, XINFO_DIAMOND, 1.0f, TEXT_WHITE, 0xFF);
}
static inline void draw_pulse(f32 X, f32 Y, u16 WIDTH, u16 HEIGHT, f32 SCALE, u8 ALPHA) {
  Y -= HEIGHT * SCALE / 2.0f;
  X -= WIDTH * SCALE / 2.0f;
  draw_picture(X, Y, XINFO_DIAMOND, SCALE, TEXT_WHITE, ALPHA);
}

// the third page's panel with the unit's biorhythm, from 20 turns ago to 20 turns ahead. the mark of this turn stands in the
// middle, and its pulse is larger the better the unit feels
void UnitStatusDrawRhythm(const Disp8008A00C *WINDOW) {
  Unit802BB9C4 *UNIT = WINDOW->UNIT;
  f32 LEFT;
  f32 TOP;
  f32 LINE_X;
  f32 LINE_Y;
  f32 NEXT_RHYTHM;
  f32 TURN_X;
  f32 FROM;
  f32 TO;
  f32 NOW_Y;
  f32 Y;
  f32 NOW;
  f32 MIDDLE;
  f32 RHYTHM;
  f32 X;
  f32 SCALE;
  s32 i;
  s32 PART;
  s32 OFFSET;
  ResFixA *HEADER;
  u16 WIDTH;
  u16 HEIGHT;
  u8 ALPHA;

  if (!lbl_803757A0) {
    lbl_8037579C = 0;
    lbl_803757A0 = 1;
  }
  X = WINDOW->PAGE_X;
  Y = 44.0f + WINDOW->PAGE_Y;
  lbl_8037579C = lbl_8037579C == 30 ? 0 : lbl_8037579C + 1;
  DrawPanel(PANEL_ALPHA, 0, X, Y, 274.0f, 167.0f);
  move_depth(-1.0f);
  draw_title(5.0f + X, 10.0f + Y, 100.0f, TEXT_STEEL_BLUE, MessageGet(XINFO_STR_MD_BIO_E));
  // five lines from good to bad, the one in the middle is white
  LEFT = 16.0f + X;
  TOP = 48.0f + Y;
  LINE_X = 16.0f + X;
  LINE_Y = 9.6f + TOP;
  for (i = 0; i < 5; i++) {
    draw_line(LINE_X, LINE_Y, 240.0f + LINE_X, LINE_Y, *TextColorGet(i == 2));
    LINE_Y += 19.2f;
  }
  MIDDLE = 48.0f + TOP;
  for (i = 0; i < TURNS_SHOWN; i++) {
    RHYTHM = UnitGetRhythm(UNIT, RhythmDay(&lbl_8033A708.F3C0) + i - TURN_NOW);
    NEXT_RHYTHM = UnitGetRhythm(UNIT, i + (RhythmDay(&lbl_8033A708.F3C0) - (TURN_NOW - 1)));
    move_depth(-1.0f);
    TURN_X = LEFT + i * TURN_WIDTH;
    for (PART = 0, OFFSET = 0; PART < 2; PART++, OFFSET += TURN_WIDTH / 2) {
      FROM = Ease(EASE_LINEAR, RHYTHM, NEXT_RHYTHM, OFFSET, 6.0f);
      TO = Ease(EASE_LINEAR, RHYTHM, NEXT_RHYTHM, OFFSET + TURN_WIDTH / 2, 6.0f);
      draw_line(OFFSET + TURN_X, MIDDLE - 48.0f * FROM, (OFFSET + TURN_WIDTH / 2) + TURN_X, MIDDLE - 48.0f * TO, *TextColorGet(TEXT_WHITE));
    }
    move_depth(-1.0f);
    if (i == TURN_NOW) {
      HEADER = picture_header(lbl_803757BC, XINFO_DIAMOND);
      WIDTH = HEADER->width;
      HEIGHT = HEADER->height;
      NOW = Ease(EASE_LINEAR, RHYTHM, NEXT_RHYTHM, 0.0f, 6.0f);
      NOW_Y = MIDDLE - 48.0f * NOW;
      draw_mark(TURN_X, NOW_Y, WIDTH, HEIGHT);
      SCALE = Ease(EASE_LINEAR, 0.0f, lbl_80377838 + 2.5f * (0.5f * NOW + 0.5f), lbl_8037579C, 30.0f);
      ALPHA = Ease(EASE_LINEAR, 255.0f, 0.0f, lbl_8037579C, 30.0f);
      draw_pulse(TURN_X, NOW_Y, WIDTH, HEIGHT, SCALE, ALPHA);
    }
    move_depth(2.0f);
  }
  move_depth(1.0f);
}
