#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/proto/menu_functions.h"
#pragma force_active off

// draws the panel of a list of items. a high one has an ornament halfway down, between the weapons and the other items
void DrawItemsPanel(u8 ALPHA, u8 COLORS, f32 X, f32 Y, f32 WIDTH, f32 HEIGHT) {
  stretch_picture(2.0f + X, 2.0f + Y, WIDTH - 4.0f, HEIGHT - 4.0f, XINFO_BACKGROUND, *TextColorGet((u8)(COLORS + PANEL_COLORS)), ALPHA);
  move_depth(-1.0f);
  // the four corners
  draw_plain_picture(X, Y, XINFO_ITEMS_TOP_LEFT);
  draw_plain_picture(X + WIDTH - 32.0f, Y, XINFO_ITEMS_TOP_RIGHT);
  draw_plain_picture(X, Y + HEIGHT - 11.0f, XINFO_ITEMS_BOTTOM_LEFT);
  draw_plain_picture(X + WIDTH - 32.0f, Y + HEIGHT - 35.0f, XINFO_ITEMS_BOTTOM_RIGHT);
  // the edges between them
  stretch_picture(32.0f + X, Y, WIDTH - 32.0f - 32.0f, 8.0f, XINFO_PLAIN_ROW, *TextColorGet(TEXT_WHITE), 0xFF);
  stretch_picture(32.0f + X, Y + HEIGHT - 6.0f, WIDTH - 32.0f - 32.0f, 8.0f, XINFO_ITEMS_BOTTOM, *TextColorGet(TEXT_WHITE), 0xFF);
  stretch_picture(X, 37.0f + Y, 8.0f, HEIGHT - 37.0f - 11.0f, XINFO_ITEMS_LEFT, *TextColorGet(TEXT_WHITE), 0xFF);
  stretch_picture(X + WIDTH - 5.0f, 13.0f + Y, 8.0f, HEIGHT - 13.0f - 35.0f, XINFO_ITEMS_RIGHT, *TextColorGet(TEXT_WHITE), 0xFF);
  if (HEIGHT >= 200.0f) {
    draw_plain_picture(X, (HEIGHT - 24.0f) / 2.0f + Y, XINFO_ITEMS_MIDDLE_LEFT);
    draw_plain_picture(X + WIDTH - 32.0f + 1.0f, (HEIGHT - 24.0f) / 2.0f + Y, XINFO_ITEMS_MIDDLE_RIGHT);
  }
  move_depth(1.0f);
}
