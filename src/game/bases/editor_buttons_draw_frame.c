#include "m2c/m2c_prelude.h"
#include "game/proto/Prim2D.h"
#include "game/proto/bases_draw.h"
#pragma cplusplus on
#include "game/gxcolor.h"
#include "game/bases/string_editor_windows.h"
#ifdef __MWERKS__
#include "game/rect16.h"
#endif

extern "C" {
// 2
extern const f32 lbl_80379914;
}
#define AREA_DEPTH lbl_80379914

static inline s16 width(Win801D2650 *WINDOW) { return WINDOW->RIGHT - WINDOW->LEFT; }
static inline s16 height(Win801D2650 *WINDOW) { return WINDOW->BOTTOM - WINDOW->TOP; }

// draws the area behind the buttons with a grey line and a black one around it, V10 of the class
extern "C" void EditorButtonsDrawFrame(Win801D2650 *WINDOW, BasesListProc *OWNER) {
#ifdef __MWERKS__
  Rect16 AREA;
#endif
  GXColor GREY;
  GXColor BLACK;
  GXColor FILL;
  s16 WIDTH;
  s16 HEIGHT;

  WINDOW->V2(OWNER);
  WIDTH = width(WINDOW);
  HEIGHT = height(WINDOW);
  const s32 &FLAGS = WINDOW->DRAW_FLAGS;
  GREY.r = 0x4C;
  GREY.g = 0x4C;
  GREY.b = 0x4C;
  GREY.a = 0xFF;
  BLACK.r = 0;
  BLACK.g = 0;
  BLACK.b = 0;
  BLACK.a = 0xFF;
  FILL.r = 0x10;
  FILL.g = 0xE;
  FILL.b = 0xF;
  FILL.a = 0xFF;
  LineDraw((s16)1, (s16)0, (s16)(WIDTH - 1), (s16)0, FLAGS, &GREY);
  LineDraw((s16)1, HEIGHT, (s16)(WIDTH - 1), HEIGHT, FLAGS, &GREY);
  LineDraw((s16)0, (s16)1, (s16)0, (s16)(HEIGHT - 1), FLAGS, &GREY);
  LineDraw((s16)(WIDTH - 1 + 1), (s16)1, (s16)(WIDTH - 1 + 1), (s16)(HEIGHT - 1), FLAGS, &GREY);
  LineDraw((s16)1, (s16)1, (s16)(WIDTH - 1), (s16)1, FLAGS, &BLACK);
  LineDraw((s16)1, (s16)(HEIGHT - 1), (s16)(WIDTH - 1), (s16)(HEIGHT - 1), FLAGS, &BLACK);
  LineDraw((s16)1, (s16)1, (s16)1, (s16)(HEIGHT - 1), FLAGS, &BLACK);
  LineDraw((s16)(WIDTH - 1), (s16)1, (s16)(WIDTH - 1), (s16)(HEIGHT - 1), FLAGS, &BLACK);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(AREA_DEPTH);
  Gfx2DStateEnd();
#ifdef __MWERKS__
  AREA.x0 = 1;
  AREA.y0 = 1;
  AREA.x1 = WIDTH - 1;
  AREA.y1 = HEIGHT - 1;
  PlainRectDraw(1, 1, FLAGS, &AREA, &FILL, 0);
#else
  // the same quad without a texture
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, FLAGS | 2);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(1, 1, (s16)(WIDTH - 2), (s16)(HEIGHT - 2));
  Gfx2DSetGXColor(FILL);
  Gfx2DEndDraw();
#endif
}

#ifndef __MWERKS__
void Win801D2650::V10(BasesListProc *OWNER) { EditorButtonsDrawFrame(this, OWNER); }
#endif
