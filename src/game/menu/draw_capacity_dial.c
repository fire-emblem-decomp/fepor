#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/menu/unit_status_strings.h"
#include "game/menu/capacity_dial_radii.h"
#include "game/proto/menu_functions.h"
#pragma force_active off
#pragma use_lmw_stmw on

#ifdef PORT_GAME_SDK
double sin(double);
double cos(double);
#endif

// how bright the used part of the dial is now, from 0.5 to 1 and back, its step, and whether each has its first value
extern f32 lbl_8037578C;
extern s8 lbl_80375790;
extern f32 lbl_80375794;
extern s8 lbl_80375798;
extern const GXColor lbl_80377730;
extern const GXColor lbl_80377734;

// how far a disc is moved. the original's last one takes what happens to lie behind the table, a host keeps it in the middle, where
// the others cover it
#ifdef __MWERKS__
#define DISC_SHIFT(TABLE, DISC) ((TABLE).V[DISC])
#else
#define DISC_SHIFT(TABLE, DISC) ((DISC) < 9 ? (TABLE).V[DISC] : 0.0f)
#endif

static inline void set_color(GXColor *COLOR, const GXColor *FROM) {
  COLOR->r = FROM->r;
  COLOR->g = FROM->g;
  COLOR->b = FROM->b;
  COLOR->a = FROM->a;
}

// draws the dial of the skill capacity: a disc that fills up clockwise from the top, USED of CAPACITY. behind it stand eight
// more in the colour of the glow, moved a little to every side. a ninth reads one place past the ends of the two tables
void DrawCapacityDial(sptr CAPACITY, f32 X, f32 Y, f32 USED) {
  f32 FROM_SIN;
  f32 TO;
  f32 FROM_COS;
  f32 TO_SIN;
  f32 TO_COS;
  f32 FROM;
  s32 i;
  f32 CENTRE_X;
  f32 CENTRE_Y;
  f32 OUTER;
  f32 DISC_X;
  f32 DISC_Y;
  f32 INNER;
  f32 REST;
  s32 DISC;
  s32 FULL;
  Radii802756A4 SHIFT_X;
  Radii802756A4 SHIFT_Y;
  GXColor COLOR;
  GXColor DARK;
  GXColor GLOW;

  FULL = (s32) USED;
  REST = USED - (f32) FULL;
  draw_plain_picture(X, Y, XINFO_PANEL_CAPACITY);
  move_depth(-0.01f);
  TextQueueStyled(36.0f + X, 28.0f + Y, TEXT_BLACK, 0, 0, XINFO_STR_NUMBER_2, 1.0f, 0.0f, FULL);
  TextQueueStyled(59.0f + X, 28.0f + Y, TEXT_DARK_GREEN, 0, 0, XINFO_STR_SLASH_NUMBER_2, 1.0f, 0.0f, CAPACITY);
  SHIFT_X = lbl_802756A4;
  SHIFT_Y = lbl_802756C8;
  if (!lbl_80375790) {
    lbl_80375790 = 1;
    lbl_8037578C = 0.0f;
  }
  if (!lbl_80375798) {
    lbl_80375798 = 1;
    lbl_80375794 = 0.02f;
  }
  lbl_8037578C += lbl_80375794;
  if (lbl_8037578C >= 1.0f) {
    lbl_8037578C = 1.0f;
    lbl_80375794 = -0.02f;
  }
  if (lbl_8037578C <= 0.5f) {
    lbl_8037578C = 0.5f;
    lbl_80375794 = 0.02f;
  }
  if (CAPACITY != 0) {
    INNER = 12.0f;
    OUTER = 49.0f;
    CENTRE_X = 62.0f + X;
    CENTRE_Y = 118.0f + Y;
    for (DISC = 0; DISC < 10; DISC++) {
      Gfx2DStateBegin();
      if (DISC == 0) {
        Gfx2DStateTexture(NULL, 0x12);
      } else {
        Gfx2DStateTexture(NULL, 0x22);
      }
      Gfx2DStateEnd();
      move_depth(-0.01f);
      DISC_X = lbl_8037578C * DISC_SHIFT(SHIFT_X, DISC) + CENTRE_X;
      DISC_Y = lbl_8037578C * DISC_SHIFT(SHIFT_Y, DISC) + CENTRE_Y;
      for (i = 0; i < FULL + 1; i++) {
        if (i >= CAPACITY) break;
        FROM = 1.570796f - 3.141592f * (2.0f * ((f32) i / (f32) CAPACITY));
        if (i == FULL) {
          TO = 1.570796f - 3.141592f * (2.0f * (((f32) i + REST) / (f32) CAPACITY));
        } else {
          TO = 1.570796f - 3.141592f * (2.0f * ((f32) (i + 1) / (f32) CAPACITY));
        }
        FROM_SIN = sin(FROM);
        FROM_COS = cos(FROM);
        TO_SIN = sin(TO);
        TO_COS = cos(TO);
        if (DISC == 0) {
          DARK = lbl_80377730;
          set_color(&COLOR, &DARK);
        } else {
          GLOW = lbl_80377734;
          GLOW.r = 5.0f * lbl_8037578C;
          GLOW.g = (u8) (10.0f * lbl_8037578C) + 10;
          GLOW.b = (u8) (20.0f * lbl_8037578C) + 10;
          set_color(&COLOR, &GLOW);
        }
        Gfx2DBeginDraw(3);
        Gfx2DSetCorner1(FROM_COS * INNER + DISC_X, DISC_Y - FROM_SIN * INNER, 0.0f, 0.0f);
        Gfx2DSetCorner3(FROM_COS * OUTER + DISC_X, DISC_Y - FROM_SIN * OUTER, 0.0f, 0.0f);
        Gfx2DSetCorner4(TO_COS * INNER + DISC_X, DISC_Y - TO_SIN * INNER, 0.0f, 0.0f);
        Gfx2DSetCorner2(TO_COS * OUTER + DISC_X, DISC_Y - TO_SIN * OUTER, 0.0f, 0.0f);
        Gfx2DSetCornerColors(COLOR, COLOR, COLOR, COLOR);
        Gfx2DEndDraw();
      }
    }
  }
  move_depth(0.11f);
}
