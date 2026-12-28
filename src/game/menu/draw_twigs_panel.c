#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/proto/menu_functions.h"
#pragma force_active off

// draws a panel with twigs in the corners of its frame, as around the supports. COLORS as in DrawPanel
void DrawTwigsPanel(u8 ALPHA, u8 COLORS, f32 X, f32 Y, f32 WIDTH, f32 HEIGHT) {
  stretch_picture(2.0f + X, 2.0f + Y, WIDTH - 4.0f, HEIGHT - 4.0f, XINFO_BACKGROUND, *TextColorGet((u8)(COLORS + PANEL_COLORS)), ALPHA);
  move_depth(-1.0f);
  // the four corners
  draw_plain_picture(X, Y, XINFO_TWIGS_TOP_LEFT);
  draw_plain_picture(X + WIDTH - 30.0f, Y, XINFO_TWIGS_TOP_RIGHT);
  draw_plain_picture(X, Y + HEIGHT - 12.0f, XINFO_TWIGS_BOTTOM_LEFT);
  draw_plain_picture(X + WIDTH - 30.0f, Y + HEIGHT - 12.0f, XINFO_TWIGS_BOTTOM_RIGHT);
  // the edges between them
  stretch_picture(32.0f + X, Y, WIDTH - 32.0f - 30.0f, 8.0f, XINFO_TWIGS_TOP, *TextColorGet(TEXT_WHITE), 0xFF);
  stretch_picture(32.0f + X, Y + HEIGHT - 7.0f, WIDTH - 32.0f - 30.0f, 8.0f, XINFO_TWIGS_BOTTOM, *TextColorGet(TEXT_WHITE), 0xFF);
  stretch_picture(1.0f + X, 13.0f + Y, 8.0f, HEIGHT - 12.0f - 12.0f, XINFO_PLAIN_COLUMN, *TextColorGet(TEXT_WHITE), 0xFF);
  stretch_picture_mirrored(X + WIDTH - 9.0f, 13.0f + Y, 8.0f, HEIGHT - 12.0f - 12.0f, XINFO_PLAIN_COLUMN, *TextColorGet(TEXT_WHITE), 0xFF);
  move_depth(1.0f);
}
