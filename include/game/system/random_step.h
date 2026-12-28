#ifndef GAME_RANDOM_STEP_H
#define GAME_RANDOM_STEP_H
#include "game/system/rnd_seeds.h"

// the next number of the game, 0 to 65535, from the last three. the state is kept in every save
static inline u16 next_random(void) {
  u16 NEXT = (lbl_803753F0[1] << 11) + (lbl_803753F0[0] >> 5);
  lbl_803753F0[2] <<= 1;
  if (lbl_803753F0[1] & 0x8000) lbl_803753F0[2]++;
  NEXT ^= lbl_803753F0[2];
  lbl_803753F0[2] = lbl_803753F0[1];
  lbl_803753F0[1] = lbl_803753F0[0];
  lbl_803753F0[0] = NEXT;
  return NEXT;
}

#endif
