// what the pages of the unit window and the panels are drawn with, all of it on the flat layer. the pictures are those of
// window/xinfo.tpl
#ifndef GAME_UNIT_WINDOW_DRAW_H
#define GAME_UNIT_WINDOW_DRAW_H

#include "game/gxcolor.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/menu/xinfo_texture.h"
#include "game/gfx/texture_palette.h"
#include "game/menu/unit_status_literals.h"
#include "game/menu/unit_window_colors.h"
#include "game/text/text_colors.h"
#include "game/menu/xinfo_pictures.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/text_draw.h"
#include "game/proto/text_color_get.h"

// how solid the background of a panel is, and the number of the first background colour in the table of TextColorGet
#define PANEL_ALPHA 0xB3
#define PANEL_COLORS 0x24

// what comes next is nearer by -STEP, so -1 puts it in front of what is there
static inline void move_depth(f32 STEP) {
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(STEP);
  Gfx2DStateEnd();
}

// what comes next is text
static inline void use_text(void) {
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x13);
  Gfx2DStateEnd();
}

// what comes next has a plain colour
static inline void use_plain(void) {
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x12);
  Gfx2DStateEnd();
}

// what comes next is a picture of the sheet. its number has 16 bits
static inline void use_picture(struct ResFixHdr *PICTURES, s32 PICTURE) {
  Gfx2DStateBegin();
  Gfx2DStatePicture(PICTURES, PICTURE & 0xFFFF, 0x11);
  Gfx2DStateEnd();
}

static inline struct ResFixHdr *xinfo_pictures(void) { return lbl_803757BC; }

// the header of a picture, with its size
static inline ResFixA *picture_header(struct ResFixHdr *PICTURES, u16 PICTURE) {
  return PORT_PTR(ResFixA, TexturesGet(PICTURES, PICTURE)->a);
}

// the colour of a quad and its two other corners, the last calls for it
static inline void finish_quad(const GXColor *COLOR, u8 ALPHA) {
  Gfx2DSetColor(COLOR->r, COLOR->g, COLOR->b, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

// draws a picture over a rectangle, larger or smaller than it is
static inline void stretch_picture(f32 X, f32 Y, f32 WIDTH, f32 HEIGHT, s32 PICTURE, GXColor COLOR, u8 ALPHA) {
  ResFixA *HEADER;
  f32 U;
  f32 V;
  ResFixHdr *PICTURES;

  PICTURES = xinfo_pictures();
  HEADER = picture_header(PICTURES, PICTURE);
  U = (f32) HEADER->width;
  V = (f32) HEADER->height;
  use_picture(PICTURES, PICTURE);
  Gfx2DBeginDraw(1);
  Gfx2DSetDrawDepth(0.0f);
  Gfx2DSetCorner1(X, Y, 0.0f, 0.0f);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, U, V);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

// the same upside down
static inline void stretch_picture_upside_down(f32 X, f32 Y, f32 WIDTH, f32 HEIGHT, s32 PICTURE, GXColor COLOR, u8 ALPHA) {
  ResFixA *HEADER;
  f32 V;
  f32 U;
  ResFixHdr *PICTURES;

  PICTURES = xinfo_pictures();
  HEADER = picture_header(PICTURES, PICTURE);
  U = (f32) HEADER->width;
  V = (f32) HEADER->height;
  use_picture(PICTURES, PICTURE);
  Gfx2DBeginDraw(1);
  Gfx2DSetDrawDepth(0.0f);
  Gfx2DSetCorner1(X, Y, 0.0f, V);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, U, 0.0f);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

// the same with left and right swapped
static inline void stretch_picture_mirrored(f32 X, f32 Y, f32 WIDTH, f32 HEIGHT, s32 PICTURE, GXColor COLOR, u8 ALPHA) {
  ResFixA *HEADER;
  f32 U;
  f32 V;
  ResFixHdr *PICTURES;

  PICTURES = xinfo_pictures();
  HEADER = picture_header(PICTURES, PICTURE);
  V = (f32) HEADER->height;
  U = (f32) HEADER->width;
  use_picture(PICTURES, PICTURE);
  Gfx2DBeginDraw(1);
  Gfx2DSetDrawDepth(0.0f);
  Gfx2DSetCorner1(X, Y, U, 0.0f);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, 0.0f, V);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

// draws a picture in its own size times SCALE. TINT is a TextColor
static inline void draw_picture(f32 X, f32 Y, s32 PICTURE, f32 SCALE, u8 TINT, u8 ALPHA) {
  ResFixA *HEADER;
  f32 HEIGHT;
  f32 WIDTH;
  f32 U;
  f32 V;
  ResFixHdr *PICTURES;
  GXColor COLOR;

  HEADER = picture_header(lbl_803757BC, PICTURE);
  HEIGHT = (f32) HEADER->height * SCALE;
  WIDTH = (f32) HEADER->width * SCALE;
  COLOR = *TextColorGet(TINT);
  PICTURES = xinfo_pictures();
  HEADER = picture_header(PICTURES, PICTURE);
  U = (f32) HEADER->width;
  V = (f32) HEADER->height;
  use_picture(PICTURES, PICTURE);
  Gfx2DBeginDraw(1);
  Gfx2DSetDrawDepth(0.0f);
  Gfx2DSetCorner1(X, Y, 0.0f, 0.0f);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, U, V);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

// the same in its own size, as most pictures are drawn
static inline void draw_plain_picture(f32 X, f32 Y, s32 PICTURE) {
  draw_picture(X, Y, PICTURE, 1.0f, TEXT_WHITE, 0xFF);
}

// draws a title: the text on a black strip with a round end, which is at least WIDTH long. COLOR is a TextColor
static inline void draw_title(f32 X, f32 Y, f32 WIDTH, u8 COLOR, char *TITLE) {
  if (WIDTH <= 10.0f + (f32) TextWidth(TITLE, -1, 1.0f)) {
    WIDTH = 10.0f + (f32) TextWidth(TITLE, -1, 1.0f);
  }
  use_plain();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, Y, WIDTH, 18.0f);
  Gfx2DSetOtherCorners();
  Gfx2DSetColor(0, 0, 0, 0xFF);
  Gfx2DEndDraw();
  draw_plain_picture(X + WIDTH, Y, XINFO_TITLE_END);
  move_depth(-1.0f);
  use_text();
  TextQueueStyled(10.0f + X, Y - 3.0f, COLOR, 0, 0, TITLE, 1.0f, 0.0f);
  move_depth(1.0f);
}

// draws the line of button hints at the bottom of the screen on a black strip that fades out upwards. the text begins at the
// left edge or stands in the middle
static inline void draw_hint_line(char *TEXT, u8 AT_LEFT) {
  s16 X;

  use_plain();
  Gfx2DBeginDraw(3);
  Gfx2DSetCorner1(K_0, K_390, K_0, K_0);
  Gfx2DSetCorner2(K_608, K_420, K_0, K_0);
  Gfx2DSetCornerColors(lbl_8037A960, lbl_8037A964, lbl_80377720, lbl_80377724);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  Gfx2DBeginDraw(3);
  Gfx2DSetCorner1(K_0, K_420, K_0, K_0);
  Gfx2DSetCorner2(K_608, K_450, K_0, K_0);
  Gfx2DSetCornerColors(lbl_80377728, lbl_8037772C, lbl_8037A968, lbl_8037A96C);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  move_depth(K_MINUS_1);
  use_text();
  if (AT_LEFT) {
    X = 24;
  } else {
    X = 304 - TextWidth(TEXT, -1, K_1) / 2;
  }
  TextQueueStyled(X, 407, TEXT_WHITE, 1, 0, TEXT, K_1, K_0);
  move_depth(K_1);
}

#endif
