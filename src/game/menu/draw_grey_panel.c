#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/proto/menu_functions.h"
#pragma force_active off

// draws a panel of one plain colour with a grey frame
void DrawGreyPanel(GXColor *COLOR, f32 X, f32 Y, f32 WIDTH, f32 HEIGHT) {
  s16 LEFT = 2.0f + X;
  s16 TOP = 2.0f + Y;

  use_plain();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(LEFT, TOP, 0.0f, 0.0f);
  Gfx2DSetCorner2(LEFT + (s16)(WIDTH - 4.0f), TOP + (s16)(HEIGHT - 4.0f), 0.0f, 0.0f);
  Gfx2DSetColor(COLOR->r, COLOR->g, COLOR->b, COLOR->a);
  Gfx2DEndDraw();
  move_depth(-1.0f);
  // the four corners
  draw_plain_picture(X, Y, XINFO_GREY_TOP_LEFT);
  draw_plain_picture(X + WIDTH - 24.0f, Y, XINFO_GREY_TOP_RIGHT);
  draw_plain_picture(X, Y + HEIGHT - 12.0f, XINFO_GREY_BOTTOM_LEFT);
  draw_plain_picture(X + WIDTH - 24.0f, Y + HEIGHT - 12.0f, XINFO_GREY_BOTTOM_RIGHT);
  // the edges between them
  stretch_picture(24.0f + X, 2.0f + Y, WIDTH - 24.0f - 24.0f, 8.0f, XINFO_GREY_TOP, *TextColorGet(TEXT_WHITE), 0xFF);
  stretch_picture(24.0f + X, Y + HEIGHT - 5.0f, WIDTH - 24.0f - 24.0f, 8.0f, XINFO_GREY_BOTTOM, *TextColorGet(TEXT_WHITE), 0xFF);
  stretch_picture(X, 13.0f + Y, 8.0f, HEIGHT - 12.0f - 12.0f, XINFO_GREY_LEFT, *TextColorGet(TEXT_WHITE), 0xFF);
  stretch_picture(X + WIDTH - 4.0f, 13.0f + Y, 8.0f, HEIGHT - 12.0f - 12.0f, XINFO_GREY_RIGHT, *TextColorGet(TEXT_WHITE), 0xFF);
  move_depth(1.0f);
}
