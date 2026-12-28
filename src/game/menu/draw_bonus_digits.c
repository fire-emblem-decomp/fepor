#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/menu/unit_status_strings.h"
#include "game/menu/bonus_digit_widths.h"
#include "game/proto/menu_functions.h"
#pragma force_active off
#pragma use_lmw_stmw on

#ifdef PORT_GAME_SDK
s32 abs(s32 x);
int sprintf(char *, const char *, ...);
s32 strlen(const char *);
#endif

// a sign or a digit of XINFO_BONUS_DIGITS, cut out of it at U and V
static inline void draw_digit(s16 X, s16 Y, s16 U, s16 V) {
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(X, Y, U, V);
  Gfx2DSetCorner2(X + 15, Y + 16, U + 15, V + 16);
  Gfx2DSetColor(0xFF, 0xFF, 0xFF, 0xFF);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

// draws how much a value is raised or lowered: a green number with a plus or an orange one with a minus, nothing for 0
void DrawBonusDigits(s32 BONUS, f32 X, f32 Y) {
  s32 LENGTH;
  s16 DIGIT_X;
  s16 DIGIT_Y;
  Widths8027565C WIDTHS;
  char TEXT[8];
  s16 U;
  s32 i;
  u32 NUMBER;
  s32 V;
  char *DIGIT;

  WIDTHS = lbl_8027565C;
  if (BONUS) {
    NUMBER = (abs)(BONUS);
    use_picture(lbl_803757BC, XINFO_BONUS_DIGITS);
    DIGIT_X = X;
    DIGIT_Y = Y;
    if (BONUS > 0) {
      U = 150;
      V = 0;
    } else {
      U = 150;
      V = 16;
    }
    draw_digit(DIGIT_X, DIGIT_Y, U, V);
    sprintf(TEXT, XINFO_STR_NUMBER, NUMBER);
    LENGTH = strlen(TEXT);
    DIGIT_X = 15.0f + X;
    DIGIT_Y = Y;
    V = BONUS > 0 ? 0 : 16;
    for (i = 0, DIGIT = TEXT; i < LENGTH; i++, DIGIT++) {
      draw_digit(DIGIT_X, DIGIT_Y, (*DIGIT - '0') * 15, V);
      DIGIT_X += WIDTHS.w[*DIGIT - '0'];
    }
  }
}
