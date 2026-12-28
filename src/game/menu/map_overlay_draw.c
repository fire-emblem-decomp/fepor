#include "m2c/m2c_prelude.h"
#include "game/proto/Prim2D.h"
#include "game/gfx/gfx2d_queue.h"

#pragma cplusplus on

#include "game/gxcolor.h"

struct ColorWindow {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();  // moves the 2d matrix to its client area
  s32 REFERENCES;
  s16 ID;
  s16 LEFT;
  s16 TOP;
  s16 RIGHT;
  s16 BOTTOM;
  s16 CLIENT_LEFT;
  s16 CLIENT_TOP;
  s16 CLIENT_RIGHT;
  s16 CLIENT_BOTTOM;
  s16 ROOT_X;
  s16 ROOT_Y;
  GXColor COLOR;
  u8 PAD22[0x12];
  s32 DRAW_FLAGS;
};

extern "C" {

// draws a plain window, its client area in one colour
void MapOverlayDraw(ColorWindow *WINDOW) {
  WINDOW->v3();
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 2);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(0.0f, 0.0f, (s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT), (s16)(WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP));
  Gfx2DSetGXColor(WINDOW->COLOR);
  Gfx2DEndDraw();
}
}
