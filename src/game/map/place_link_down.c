#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions_apart.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"
#pragma use_lmw_stmw on

#pragma opt_common_subs off
static inline s32 distance(s32 A, s32 B) { return (A - B) < 0 ? -(A - B) : (A - B); }
#pragma opt_common_subs reset
static inline u8 comes_before(Pos802F99C0 *A, Pos802F99C0 *B) {
  if (B->y == A->y) {
    return B->x > A->x;
  }
  return B->y > A->y;
}

// links a place to the nearest one below it, itself when there is none. of two as near as each other it takes the one higher up, then further left
s32 PlaceLinkDown(Pos802F99C0 *PLACE, s32 *UNUSED_ARGUMENT) {
  s16 NEAREST;
  Pos802F99C0 *FOUND;
  s32 i;
  Pos802F99C0 *OTHER;
  s32 STEPS_Y;
  s32 STEPS_X;
  s16 STEPS;
  s8 Y;

  NEAREST = 0x7FFF;
  FOUND = NULL;
  for (i = 0; i < lbl_802F99C0.count; i++) {
    OTHER = (Pos802F99C0 *)KouhoListGet(&lbl_802F99C0, i);
    if (PLACE == OTHER) {
      continue;
    }
    Y = OTHER->y;
    if (PLACE->y >= Y) {
      continue;
    }
    STEPS_Y = PLACE->y - Y;
    if (STEPS_Y < 0) {
      // the cast only stops mwcc turning this into its branchless abs, the original branches
      STEPS_Y = -(s32)STEPS_Y;
    }
    STEPS_X = distance((s16)PLACE->x, OTHER->x);
    STEPS = STEPS_X + STEPS_Y;
    if (NEAREST < STEPS) {
      continue;
    }
    if (FOUND == NULL || NEAREST != STEPS || comes_before(OTHER, FOUND)) {
      NEAREST = STEPS;
      FOUND = OTHER;
    }
  }
  PLACE->DOWN = FOUND != NULL ? FOUND : PLACE;
  return FOUND != NULL;
}
