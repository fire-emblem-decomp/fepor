#include "m2c/m2c_prelude.h"
#include "game/proto/arena.h"
#include "game/gfx/prim2d_strings.h"

// the memory for the 2d queue
void *Gfx2DAllocQueue(void *SIZE) {
  return ArenaAlloc((s32)SIZE, (char *)((u8 *)(lbl_802709E8 + 0x3a)), 0);
}
