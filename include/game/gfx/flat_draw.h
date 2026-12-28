// short names for what almost every screen does on the flat layer. unit_window_draw.h has the same for the unit window
#ifndef GAME_FLAT_DRAW_H
#define GAME_FLAT_DRAW_H

#include "game/gfx/gfx2d_queue.h"
#include "game/proto/Prim2D.h"

// what comes next is nearer by -STEP, so -1 puts it in front of what is there
static inline void move_depth(f32 STEP) {
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(STEP);
  Gfx2DStateEnd();
}

// what comes next is text
static inline void use_text(void) {
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x13);
  Gfx2DStateEnd();
}

// what comes next has a plain colour
static inline void use_plain(void) {
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x12);
  Gfx2DStateEnd();
}

#endif
