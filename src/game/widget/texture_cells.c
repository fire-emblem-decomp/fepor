#include "m2c/m2c_prelude.h"
#include "game/proto/texture_cells.h"
#include "game/proto/Prim2D.h"
#include "game/rect32.h"
#include "game/widget/texture_widget.h"
#include "game/port_divw.h"

// draws from a "Texture" of a layout, a file cut into cells of one size. CELL counts from left to right and then down, PAGE is the
// picture in the file, and the last cell stands for all behind it

#pragma use_lmw_stmw on
#define TEXTURE ((Widget800E4084 *)OBJECT)

static inline void draw_part(void *OBJECT, s32 LEFT, s32 TOP, s32 RIGHT, s32 BOTTOM, s32 X, s32 Y, s32 END_X, s32 END_Y,
  s32 DEPTH, s32 R, s32 G, s32 B, s32 A, s32 PAGE) {
  s32 HEIGHT;
  s32 WIDTH;

  if (TEXTURE->TEX != NULL) {
    WIDTH = END_X - X;
    HEIGHT = END_Y - Y;
    Gfx2DStateBegin();
    Gfx2DStateTransform(0.0f, 0.0f, (f32)DEPTH, 1.0f);
    Gfx2DStatePicture(TEXTURE->TEX, PAGE, TEXTURE->F6C);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
    Gfx2DSetPictureRect(LEFT, TOP, RIGHT, BOTTOM);
    Gfx2DSetColor(R, G, B, A);
    Gfx2DEndDraw();
  }
}

// where something ends that begins at X and Y
static inline void set_end(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 *END_X, s32 *END_Y) {
  *END_X = X + WIDTH;
  *END_Y = Y + HEIGHT;
}

static inline void cell_start(void *OBJECT, s32 CELL, s32 *LEFT, s32 *TOP) {
  s32 COUNT;
  s32 COLUMNS;

  COUNT = TEXTURE->CELLS;
  if (CELL >= COUNT) {
    CELL = COUNT - 1;
  }
  COLUMNS = TEXTURE->COLS;
  *LEFT = TEXTURE->SRCX + (TEXTURE->CELLW * PORT_REMW(CELL, COLUMNS));
  *TOP = TEXTURE->SRCY + (TEXTURE->CELLH * PORT_DIVW(CELL, COLUMNS));
}

#pragma push
#pragma optimization_level 3
// draws a cell mirrored
void TextureDrawCellFlipped(void *OBJECT, void *CONTEXT, s32 CELL, s32 X, s32 Y, s32 DEPTH, u8 R, u8 G, s32 B, s32 A, s32 PAGE) {
  s32 END_X;
  s32 END_Y;
  s32 BOTTOM;
  s32 TOP;
  s32 LEFT;
  s32 RIGHT;

#ifndef __MWERKS__
  // the cell size is read before draw_part tests the texture
  if (OBJECT == NULL) return;
#endif
  set_end(X, Y, TEXTURE->CELLW, TEXTURE->CELLH, &END_X, &END_Y);
  cell_start(OBJECT, CELL, &LEFT, &TOP);
  RIGHT = LEFT;
  LEFT += TEXTURE->CELLW;
  BOTTOM = TOP + TEXTURE->CELLH;
  draw_part(OBJECT, LEFT, TOP, RIGHT, BOTTOM, X, Y, END_X, END_Y, DEPTH, R, G, B, A, PAGE);
}
#pragma pop

// draws a cell with another width and height
void TextureDrawCellSized(void *OBJECT, void *CONTEXT, s32 CELL, s32 X, s32 Y, s32 DEPTH, s32 WIDTH, s32 HEIGHT, s32 R, s32 G, s32 B, s32 A, s32 PAGE) {
  s32 BOTTOM;
  s32 RIGHT;
  s32 TOP;
  s32 LEFT;
  s32 END_X;
  s32 END_Y;

#ifndef __MWERKS__
  if (OBJECT == NULL) return;
#endif
  set_end(X, Y, WIDTH, HEIGHT, &END_X, &END_Y);
  cell_start(OBJECT, CELL, &LEFT, &TOP);
  RIGHT = LEFT + TEXTURE->CELLW;
  BOTTOM = TOP + TEXTURE->CELLH;
  draw_part(OBJECT, LEFT, TOP, RIGHT, BOTTOM, X, Y, END_X, END_Y, DEPTH, R, G, B, A, PAGE);
}

// draws a cell SCALE times as large
// the body stands in an inline of its own in the original
static inline void draw_scaled(void *OBJECT, void *CONTEXT, s32 CELL, s32 X, s32 Y, s32 DEPTH, s32 R, f32 SCALE, s32 G, s32 B, s32 A, s32 PAGE) {
  s32 END_Y;
  s32 END_X;
  s32 LEFT;
  s32 TOP;
  s32 RIGHT;
  s32 BOTTOM;

#ifndef __MWERKS__
  if (OBJECT == NULL) return;
#endif
  set_end(X, Y, (s32)((f32)TEXTURE->CELLW * SCALE), (s32)((f32)TEXTURE->CELLH * SCALE), &END_X, &END_Y);
  cell_start(OBJECT, CELL, &LEFT, &TOP);
  RIGHT = LEFT + TEXTURE->CELLW;
  BOTTOM = TOP + TEXTURE->CELLH;
  draw_part(OBJECT, LEFT, TOP, RIGHT, BOTTOM, X, Y, END_X, END_Y, DEPTH, R, G, B, A, PAGE);
}

void TextureDrawCellScaled(void *OBJECT, void *CONTEXT, s32 CELL, s32 X, s32 Y, s32 DEPTH, u8 R, f32 SCALE, s32 G, s32 B, s32 A, s32 PAGE) {
  draw_scaled(OBJECT, CONTEXT, CELL, X, Y, DEPTH, R, SCALE, G, B, A, PAGE);
}

// draws a cell
void TextureDrawCell(void *OBJECT, void *CONTEXT, s32 CELL, s32 X, s32 Y, s32 DEPTH, s32 R, s32 G, s32 B, s32 A, s32 PAGE) {
  s32 END_X;
  s32 END_Y;
  s32 BOTTOM;
  s32 RIGHT;
  s32 TOP;
  s32 LEFT;

#ifndef __MWERKS__
  if (OBJECT == NULL) return;
#endif
  set_end(X, Y, TEXTURE->CELLW, TEXTURE->CELLH, &END_X, &END_Y);
  cell_start(OBJECT, CELL, &LEFT, &TOP);
  RIGHT = LEFT + TEXTURE->CELLW;
  BOTTOM = TOP + TEXTURE->CELLH;
  draw_part(OBJECT, LEFT, TOP, RIGHT, BOTTOM, X, Y, END_X, END_Y, DEPTH, R, G, B, A, PAGE);
}

// draws any part of the picture into any rectangle
void TextureDrawPart(void *OBJECT, void *CONTEXT, Rect32 *PART, Rect32 *PLACE, s32 DEPTH, s32 R, s32 G, s32 B, s32 A, s32 PAGE) {
  s32 WIDTH;
  s32 HEIGHT;
  s32 X;
  s32 Y;

#ifndef __MWERKS__
  if (OBJECT == NULL) return;
#endif
  if (TEXTURE->TEX != NULL) {
    X = PLACE->x0;
    Y = PLACE->y0;
    WIDTH = PLACE->x1 - X;
    HEIGHT = PLACE->y1 - Y;
    Gfx2DStateBegin();
    Gfx2DStateTransform(0.0f, 0.0f, (f32)DEPTH, 1.0f);
    Gfx2DStatePicture(TEXTURE->TEX, PAGE, TEXTURE->F6C);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
    Gfx2DSetPictureRect(PART->x0, PART->y0, PART->x1, PART->y1);
    Gfx2DSetColor(R, G, B, A);
    Gfx2DEndDraw();
  }
}
