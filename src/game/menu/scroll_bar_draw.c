#include "m2c/m2c_prelude.h"
#include "game/proto/Prim2D.h"
#pragma cplusplus on

#ifdef __MWERKS__
#include "game/menu/window_scroll_bar_parts.h"

extern "C" {
#include "game/bases/scroll_bar_parts.h"

// draws a scroll bar when there is more than fits: the bar with its handle, and an arrow at each end that has more
void ScrollBarDraw(ScrollBar8013FBAC *BAR, s32 OWNER) {
  f32 STEP;

  if (BAR->TOTAL > BAR->VISIBLE) {
    BAR->v3(OWNER);
    Gfx2DStateBegin();
    Gfx2DStateTexture((Gfx2DWords8 *)NULL, (u16)(BAR->DRAW_FLAGS | 0x10));
    Gfx2DStateEnd();
    s16 LENGTH = BAR->v9();
    STEP = (f32)LENGTH / (f32)BAR->TOTAL;
    ScrollBarDrawParts((s8)BAR->STYLE, 0, 0, (s16)(BAR->CLIENT_RIGHT - BAR->CLIENT_LEFT), (s16)(BAR->CLIENT_BOTTOM - BAR->CLIENT_TOP),
                (s16)(STEP * BAR->SCROLL), (s16)(STEP * BAR->VISIBLE), BAR->DRAW_FLAGS | 0x10);
    BAR->FIRST.ACTIVE = BAR->SCROLL > 0;
    BAR->LAST.ACTIVE = BAR->SCROLL < BAR->TOTAL - BAR->VISIBLE;
    BAR->FIRST.v9(BAR->DRAW_FLAGS);
    BAR->LAST.v9(BAR->DRAW_FLAGS);
  }
}
}
#else
#include "game/menu/window_scrollbar.h"

extern "C" void ScrollBarDraw(WindowScrollBar *BAR, BasesListProc *OWNER) {
  if (BAR != NULL) {
    BAR->V4(OWNER);
  }
}
#endif
