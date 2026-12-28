#include "m2c/m2c_prelude.h"
#include "game/proto/Prim2D.h"
#pragma cplusplus on
#include "game/bases/bases_work.h"
#include "game/bases/forge_color_window.h"

extern "C" {
void DrawMovingHand(s32 X, s32 Y, s32 MOVES);
extern const f32 lbl_80379478;
}

static inline u8 is_running(BasesListProc *OWNER) {
  u8 IS = 0;
  const Proc802B0BB8 *PROCESS = reinterpret_cast<const Proc802B0BB8 *>(OWNER);
  if (PROCESS->HOLD == 0 && PROCESS->FREEZE == 0) IS = 1;
  return IS;
}

static inline void *top_window(BasesListProc *OWNER) {
  const LinkList &WINDOWS = OWNER->W.LIST;
  return WINDOWS.COUNT ? reinterpret_cast<const LinkPtr *>(WINDOWS.END.PREV)->VAL : 0;
}

static inline s32 has_input(BasesListProc *OWNER, V802A16C4 *WINDOW) {
  s32 HAS = 0;
  if (is_running(OWNER) && top_window(OWNER) == WINDOW) HAS = 1;
  return HAS;
}

// draws the hand of the window for the colour. it goes half of the way to its place on every tick
extern "C" void ForgeColorsDrawCursor(V802A16C4 *WINDOW, BasesListProc *OWNER) {
  s16 X;
  s32 MOVES;
  s16 Y;

  WINDOW->V3(OWNER);
  switch (WINDOW->ROW) {
  case FORGE_COLOR_PALETTE:
    Y = 16;
    X = WINDOW->COLOR * 26 + 27;
    break;
  case FORGE_COLOR_NONE:
    X = 36;
    Y = 64;
    break;
  case FORGE_COLOR_END:
    X = 144;
    Y = 64;
    break;
  }
  if (WINDOW->CURSOR_X < 0 || WINDOW->CURSOR_Y < 0) {
    WINDOW->CURSOR_X = X;
    WINDOW->CURSOR_Y = Y;
  } else {
    WINDOW->CURSOR_X = (WINDOW->CURSOR_X + X + 1) >> 1;
    WINDOW->CURSOR_Y = (WINDOW->CURSOR_Y + Y + 1) >> 1;
  }
  if (WINDOW->SHOW_CURSOR) {
    MOVES = has_input(OWNER, WINDOW);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(lbl_80379478);
    Gfx2DStateEnd();
    DrawMovingHand(WINDOW->CURSOR_X, WINDOW->CURSOR_Y, MOVES);
  }
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}

#ifndef __MWERKS__
void V802A16C4::V5(BasesListProc *CONTEXT) {
  ForgeColorsDrawCursor(this, CONTEXT);
}
#endif
