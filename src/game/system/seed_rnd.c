#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/random_step.h"

// starts the game's random numbers over from a seed: three numbers of a table, then up to 22 steps
void SeedRnd(u32 SEED) {
  RngSeeds80270AA8 TABLE;
  u32 FIRST;
  s32 i;

  TABLE = lbl_80270AA8;
  FIRST = SEED % 7;
  lbl_803753F0[0] = TABLE.v[FIRST & 7];
  lbl_803753F0[1] = TABLE.v[(FIRST + 1) & 7];
  lbl_803753F0[2] = TABLE.v[(FIRST + 2) & 7];
  for (i = 0; i < (s32)(SEED % 23); i++) {
    next_random();
  }
}
