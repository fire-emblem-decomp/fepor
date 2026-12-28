#include "m2c/m2c_prelude.h"
#include "game/proto/tex_db.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/rect32.h"
#include "game/widget/placed_widget.h"
#include "game/widget/layer_functions.h"
#include "game/proto/Prim2D.h"

#pragma use_lmw_stmw on
extern const f32 lbl_80378290; // 0
extern const f32 lbl_80378294; // 1

// fills a rectangle for a widget (slot 7)
void WidgetFillRect(Widget800E3540 *WIDGET, Rect32 RECT, s32 R, s32 G, s32 B, s32 A) {
  s32 WIDTH;
  s32 HEIGHT;
  s32 X;
  s32 Y;

  X = RECT.x0;
  Y = RECT.y0;
  WIDTH = RECT.x1 - X;
  HEIGHT = RECT.y1 - Y;
  Gfx2DStateBegin();
  Gfx2DStateTransform(lbl_80378290, lbl_80378290, WIDGET->F44, lbl_80378294);
  Gfx2DStateTexture(NULL, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
  Gfx2DSetColor(R, G, B, A);
  Gfx2DEndDraw();
}

// the size of a letter in the fonts
#define FONT_SIZE 24.0f

// writes a text for a widget (slot 6), white and as transparent as the widget. with SHADOW it is written a second time in black, FONT 255
// is font 5
void WidgetDrawText(Widget800E3540 *WIDGET, s32 X, s32 Y, const StrRaw *TEXT, u8 SHADOW, u8 FONT, f32 SIZE) {
  s32 ALPHA;

#ifdef __MWERKS__
  ALPHA = ((Layer800DC908 *)WIDGET->LAYERRES)->OPACITY * WIDGET->UA;
#else
#ifdef __cplusplus
  const Layer800DC908 *LAYER = static_cast<const Layer800DC908 *>(WIDGET->LAYERRES);
#else
  const Layer800DC908 *LAYER = (const Layer800DC908 *)WIDGET->BASE.LAYERRES;
#endif
  ALPHA = LAYER != NULL ? LAYER->OPACITY * (u8)WIDGET->A : (u8)WIDGET->A;
#endif
  Gfx2DStateBegin();
  Gfx2DStateTransform(lbl_80378290, lbl_80378290, WIDGET->F44, lbl_80378294);
  if (SHADOW != 0) {
    Gfx2DStateTexture(NULL, 0x33);
  } else {
    Gfx2DStateTexture(NULL, 0x13);
  }
  Gfx2DStateEnd();
  if (FONT == 0xFF) {
    FONT = 5;
  }
  Gfx2DBeginDraw(FONT);
  Gfx2DSetTextPosition(X, Y);
  SIZE = SIZE / FONT_SIZE;
  Gfx2DSetScale(SIZE);
  Gfx2DSetText(StrChars(TEXT));
  Gfx2DSetTopColor(0xFF, 0xFF, 0xFF, ALPHA);
  Gfx2DSetColor(0xFF, 0xFF, 0xFF, ALPHA);
  Gfx2DEndDraw();
  if (SHADOW != 0) {
    Gfx2DBeginDraw(FONT);
    Gfx2DSetTextPosition(X, Y);
    Gfx2DSetText(StrChars(TEXT));
    Gfx2DSetScale(SIZE);
    Gfx2DSetTopColor(0, 0, 0, ALPHA);
    Gfx2DEndDraw();
  }
}
