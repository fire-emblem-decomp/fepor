#include "m2c/m2c_prelude.h"
#include "game/proto/Prim2D.h"
#include "game/gxcolor.h"

// the arrow at the edge of a window that says there is more in this direction. the host has it as V8029F5E0::draw_arrow

#pragma cplusplus on
#pragma force_active on

// V8029F5E0 with all slots of the native table
struct ScrollArrow {
  virtual void v0();
  virtual void load_pictures();
  virtual void free_pictures();
  virtual s32 picture();
  virtual s16 tile_width();
  virtual s16 tile_height();
  virtual s16 width();
  virtual s16 height();
  virtual void v8();
  virtual void draw_arrow(s32 FLAGS);
  virtual void draw_tile(s32 FLAGS, s32 TILE, f32 X, f32 Y, f32 Z);
  void *PICTURES;
  // left, right, up, down
  s32 DIRECTION;
  u8 SHOWN;
  u8 JUMPS;
  s16 X;
  s16 Y;
  s16 Z;
  // counts up all the time, the animation has a new tile on every fourth tick
  s16 TICK;
  // not 0 for as long as the arrow jumps, after the player has used it
  s16 JUMP_TICK;
  u8 PAD18[0x20 - 0x18];
  GXColor COLOR;
  f32 DEPTH;
};

#define TILES 12
// how far it jumps, in pixels
#define JUMP 6

extern "C" {
// 0
extern const f32 lbl_80378FB8;

// the picture points to the left, the others are turned or upside down
void ScrollArrowDrawTile(ScrollArrow *ARROW, s32 FLAGS, s32 TILE, f32 X, f32 Y, f32 Z) {
  f32 WIDTH;
  f32 HEIGHT;
  f32 TILE_WIDTH;
  f32 TILE_HEIGHT;
  Gfx2DStateBegin();
  Gfx2DStatePicture(ARROW->PICTURES, ARROW->picture(), (u16)(FLAGS | 1));
  Gfx2DStateMoveDepth(ARROW->DEPTH);
  Gfx2DStateEnd();
  WIDTH = ARROW->width();
  HEIGHT = ARROW->height();
  TILE_WIDTH = ARROW->tile_width();
  TILE_HEIGHT = ARROW->tile_height();
  Gfx2DBeginDraw(2);
  Gfx2DSetDrawDepth(Z);
  Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
  Gfx2DSetPicturePart(TILE * TILE_WIDTH, lbl_80378FB8, TILE_WIDTH, TILE_HEIGHT);
  Gfx2DSetOtherCorners();
  Gfx2DSetGXColor(ARROW->COLOR);
  switch (ARROW->DIRECTION) {
  case 0:
    break;
  case 3:
    Gfx2DTurnPictureLeft();
    break;
  case 1:
    Gfx2DTurnPicture();
    Gfx2DTurnPicture();
    break;
  case 2:
    Gfx2DTurnPicture();
    break;
  }
  Gfx2DEndDraw();
  // back to where it was
  WIDTH = -ARROW->DEPTH;
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(WIDTH);
  Gfx2DStateEnd();
}

// draws the arrow and counts its animation, which is three times as fast while it jumps
void ScrollArrowDraw(ScrollArrow *ARROW, s32 FLAGS) {
  f32 X;
  f32 Y;
  f32 Z;
  s32 TILE;
  s32 AWAY;

  ARROW->TICK += 1;
  if (ARROW->JUMP_TICK != 0) {
    ARROW->TICK += 2;
    ARROW->JUMP_TICK += 1;
  }
  if ((ARROW->TICK >> 2) >= TILES) {
    ARROW->TICK = 0;
  }
  if ((ARROW->JUMP_TICK >> 2) > JUMP) {
    ARROW->JUMP_TICK = 0;
  }
  TILE = ARROW->TICK >> 2;
  X = ARROW->X;
  Y = ARROW->Y;
  Z = ARROW->Z;
  X -= ARROW->width() >> 1;
  Y -= ARROW->height() >> 1;
  if (ARROW->JUMP_TICK > 0 && ARROW->JUMPS != 0) {
    AWAY = JUMP - (ARROW->JUMP_TICK >> 2);
    switch (ARROW->DIRECTION) {
    case 0:
      X -= AWAY;
      break;
    case 1:
      X += AWAY;
      break;
    case 2:
      Y -= AWAY;
      break;
    case 3:
      Y += AWAY;
      break;
    }
  }
  if (ARROW->SHOWN != 0) {
    ARROW->draw_tile(FLAGS, TILE, X, Y, Z);
  }
}
}
