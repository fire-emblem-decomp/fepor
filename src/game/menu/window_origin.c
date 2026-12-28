#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions.h"
#include "game/menu/window_record.h"
#include "game/menu/window_corners.h"
#include "game/menu/window_point.h"
#pragma force_active off
static const u32 lbl_80378AB0__raw = 0x00000000;
#define lbl_80378AB0 (*(const f32 *)&lbl_80378AB0__raw)

/* tu file WindowSetClientOrigin */
#pragma push
void Gfx2DStateBegin(void);
f32 WindowScale(Win8029C298 *WINDOW);
void Gfx2DStateTransformAround(f32 X, f32 Y, f32 Z, f32 CENTRE_X, f32 CENTRE_Y, f32 SCALE_X, f32 SCALE_Y, f32 ANGLE);
void Gfx2DStateTexture(void *TEXTURE, u16 FLAGS);
void Gfx2DStateAlpha(s32 ALPHA);
s32 WindowAlpha(Win8029C298 *WINDOW);
void Gfx2DStateBrightness(s32 BRIGHTNESS);

void Gfx2DStateEnd(void);

#pragma force_active on
// slot 3 of a window: 0, 0 is the corner of its client area from now on, scaled around the middle of the window
void WindowSetClientOrigin(Win8029C298 *WINDOW) {
  Pt8014071C CORNER;
  s16 CENTRE_X;
  s16 CENTRE_Y;
  s16 DEPTH;

  CORNER.X = 0;
  CORNER.Y = 0;
  WindowToScreen((const Rec8014071C *)WINDOW, &CORNER, &CORNER);
  CENTRE_X = ((s16)(WINDOW->RIGHT - WINDOW->LEFT) >> 1) - WINDOW->CLIENT_LEFT;
  CENTRE_Y = ((s16)(WINDOW->BOTTOM - WINDOW->TOP) >> 1) - WINDOW->CLIENT_TOP;
  Gfx2DStateBegin();
  DEPTH = WINDOW->DEPTH + 0;
  Gfx2DStateTransformAround(CORNER.X, CORNER.Y, DEPTH, CENTRE_X, CENTRE_Y, WindowScale(WINDOW), WindowScale(WINDOW), lbl_80378AB0);
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 2);
  Gfx2DStateAlpha(WindowAlpha(WINDOW));
  Gfx2DStateBrightness(WindowDrawBrightness(WINDOW));
  Gfx2DStateEnd();
}
#pragma pop

/* tu file WindowSetOrigin */
#pragma push
#pragma force_active on
// slot 2 of a window: the same with its own corner
void WindowSetOrigin(Win8029C298 *WINDOW) {
  Pt8014071C CORNER;
  s16 DEPTH;
  s16 HEIGHT;
  s16 WIDTH;

  CORNER = *(const Pt8014071C *)&WINDOW->LEFT;
  if (WINDOW->PARENT != NULL) {
    WindowToScreen((const Rec8014071C *)WINDOW->PARENT, &CORNER, &CORNER);
  }
  Gfx2DStateBegin();
  HEIGHT = WINDOW->BOTTOM - WINDOW->TOP;
  WIDTH = WINDOW->RIGHT - WINDOW->LEFT;
  DEPTH = WINDOW->DEPTH + 0;
  Gfx2DStateTransformAround(CORNER.X, CORNER.Y, DEPTH, WIDTH >> 1, HEIGHT >> 1, WindowScale(WINDOW), WindowScale(WINDOW), lbl_80378AB0);
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 2);
  Gfx2DStateAlpha(WindowAlpha(WINDOW));
  Gfx2DStateBrightness(WindowDrawBrightness(WINDOW));
  Gfx2DStateEnd();
}
#pragma pop
