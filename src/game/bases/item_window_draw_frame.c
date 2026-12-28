#include "m2c/m2c_prelude.h"
#include "game/bases/item_window_literal.h"
#include "game/proto/Prim2D.h"
#include "game/proto/bases_draw.h"
#pragma cplusplus on
#include "game/menu/ui_constructors.h"

#define ARROW_ABOVE 1

extern "C" {
#ifdef __MWERKS__
void DrawArrow(s16 X, s16 Y, bool UP);
#else
void DrawArrow(s32 X, s32 Y, u8 UP);
#endif

static inline s32 arrow(const V802A0384 *WINDOW) { return WINDOW->ARROW; }

// draws the frame of the window with the picked item, with an arrow at its upper or lower edge
void ItemWindowDrawFrame(V802A0384 *WINDOW, BasesListProc *OWNER) {
  s16 X;
  s32 Y;
  u8 ARROW;

  WINDOW->V2(OWNER);
  KnottedGreyFrameDraw(0, 0, WINDOW->RIGHT - WINDOW->LEFT, WINDOW->BOTTOM - WINDOW->TOP, 0xFF, 0x10);
  if (WINDOW->ARROW != 0) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(lbl_803791BC);
    Gfx2DStateEnd();
    X = ((s16)(WINDOW->RIGHT - WINDOW->LEFT) >> 1) - 16;
    ARROW = arrow(WINDOW);
    if (ARROW == ARROW_ABOVE) {
      Y = -18;
    } else {
      Y = (s16)(WINDOW->BOTTOM - WINDOW->TOP) - 6;
    }
    DrawArrow(X, (s16)Y, ARROW == ARROW_ABOVE);
  }
}
}
