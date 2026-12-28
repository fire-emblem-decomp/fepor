#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/proto/menu_functions.h"
#pragma force_active off

// draws a panel with the plain bronze frame around it. COLORS picks one of the backgrounds, 0 for the usual one
void DrawPanel(u8 ALPHA, u8 COLORS, f32 X, f32 Y, f32 WIDTH, f32 HEIGHT) {
  stretch_picture(2.0f + X, 2.0f + Y, WIDTH - 4.0f, HEIGHT - 4.0f, XINFO_BACKGROUND, *TextColorGet((u8)(COLORS + PANEL_COLORS)), ALPHA);
  move_depth(-1.0f);
  // the four corners
  draw_plain_picture(X, Y, XINFO_PLAIN_TOP_LEFT);
  draw_plain_picture(X + WIDTH - 25.0f, Y, XINFO_PLAIN_TOP_RIGHT);
  draw_plain_picture(X, Y + HEIGHT - 13.0f, XINFO_PLAIN_BOTTOM_LEFT);
  draw_plain_picture(X + WIDTH - 25.0f, Y + HEIGHT - 13.0f, XINFO_PLAIN_BOTTOM_RIGHT);
  // the edges between them
  stretch_picture(25.0f + X, Y, WIDTH - 25.0f - 25.0f, 8.0f, XINFO_PLAIN_ROW, *TextColorGet(TEXT_WHITE), 0xFF);
  stretch_picture_upside_down(25.0f + X, Y + HEIGHT - 8.0f, WIDTH - 25.0f - 25.0f, 8.0f, XINFO_PLAIN_ROW, *TextColorGet(TEXT_WHITE), 0xFF);
  stretch_picture(1.0f + X, 13.0f + Y, 8.0f, HEIGHT - 13.0f - 13.0f, XINFO_PLAIN_COLUMN, *TextColorGet(TEXT_WHITE), 0xFF);
  stretch_picture_mirrored(X + WIDTH - 9.0f, 13.0f + Y, 8.0f, HEIGHT - 13.0f - 13.0f, XINFO_PLAIN_COLUMN, *TextColorGet(TEXT_WHITE), 0xFF);
  move_depth(1.0f);
}
