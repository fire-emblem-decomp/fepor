#include "m2c/m2c_prelude.h"
#include "game/widget/layer_functions.h"
#include "game/widget/rect_widget.h"
#include "game/proto/Prim2D.h"

#pragma use_lmw_stmw on
// the states of a rectangle in the draw queue: one that mixes with what is behind it, and an opaque one far behind the rest
#define RECT_BLENDED 0x10
#define RECT_DEEP 0x800

// draws a "Rect" of a layout, a rectangle in one colour. "deep" puts it behind everything
#ifdef __MWERKS__
void RectDraw(Widget800E30D0 *OBJECT) {
  Widget800E3540 *WIDGET = &OBJECT->BASE;
  u16 STATE;
  s32 WIDTH;
  s32 HEIGHT;
  s32 X;
  s32 Y;
  s32 ALPHA;

  STATE = RECT_BLENDED;
  ALPHA = ((Layer800DC908 *)WIDGET->BASE.LAYERRES)->OPACITY * WIDGET->UA;
  X = OBJECT->RECT.A;
  Y = OBJECT->RECT.B;
  WIDTH = OBJECT->RECT.C - X;
  HEIGHT = OBJECT->RECT.D - Y;
  if (OBJECT->DEEP) STATE = RECT_DEEP;
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, WIDGET->F44, 1.0f);
  Gfx2DStateTexture(0, STATE);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
  Gfx2DSetColor(WIDGET->UR, WIDGET->UG, WIDGET->UB, ALPHA);
  Gfx2DEndDraw();
}
#else
#pragma cplusplus on
void Widget800E30D0::v3(void *) {
  const Layer800DC908 *LAYER_WIDGET = static_cast<const Layer800DC908 *>(LAYERRES);
  if (LAYER_WIDGET == NULL) return;
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, F44, 1.0f);
  Gfx2DStateTexture(0, DEEP ? RECT_DEEP : RECT_BLENDED);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(RECT.A, RECT.B, RECT.C - RECT.A, RECT.D - RECT.B);
  Gfx2DSetColor(R, G, B, (u8)(LAYER_WIDGET->OPACITY * (u8)A));
  Gfx2DEndDraw();
}

PORT_C_ENTRY void RectDraw(Widget800E30D0 *OBJECT) {
  OBJECT->Widget800E30D0::v3(NULL);
}
#endif

#include "game/proto/list_box_and_window_slots.h"
