// counters behind the dc1.* rows of the state dump (port_state.cpp)
#include "m2c/m2c_prelude.h"

#include "game/gfx/gfx2d_queue.h"
#include "game/port_dc1.h"

#include <cstring>

extern "C" s32 lbl_803755BC;

extern "C" {
u32 port_dc1_floors;
u32 port_dc1_floors_wrong;
u32 port_dc1_strips;
u32 port_dc1_strips_wrong;
u32 port_dc1_shapes;
u32 port_dc1_shapes_lost;
u32 port_dc1_peeks;
u32 port_dc1_peeks_answered;
u32 port_dc1_prompt_effects;
u32 port_dc1_sands;
}

static u32 word_of(const void *BYTES) {
  const u8 *B = static_cast<const u8 *>(BYTES);
  return static_cast<u32>(B[0]) << 24 | static_cast<u32>(B[1]) << 16 | static_cast<u32>(B[2]) << 8 | B[3];
}

void port_dc1_floor(u32 COLOR) {
  port_dc1_floors++;
  if (word_of(&lbl_803755BC) != COLOR) port_dc1_floors_wrong++;
}

void port_dc1_strip(void) {
  const Gfx2DRec *STRIP = Gfx2DQueue->head->rec;
  port_dc1_strips++;
  if (word_of(STRIP->color.col) != 0 || word_of(STRIP->quad.corner[0]) != 0 || word_of(STRIP->quad.corner[1]) != 0xFF ||
      word_of(STRIP->quad.corner[2]) != 0xFF) {
    port_dc1_strips_wrong++;
  }
}

void port_dc1_shape(int OWN) {
  port_dc1_shapes++;
  if (!OWN) port_dc1_shapes_lost++;
}

void port_dc1_sand(void) { port_dc1_sands++; }

void port_dc1_peek(int ANSWERED) {
  port_dc1_peeks++;
  if (ANSWERED) port_dc1_peeks_answered++;
}
