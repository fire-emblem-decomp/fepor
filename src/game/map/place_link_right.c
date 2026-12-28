#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions_apart.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"
#pragma use_lmw_stmw on
static inline s32 absolute(s32 VALUE) { return VALUE < 0 ? -VALUE : VALUE; }

// links a place to the nearest one on its right, itself when there is none. of two as near as each other it takes the one further left, then lower down
s32 PlaceLinkRight(Pos802F99C0 *PLACE, s32 *UNUSED_ARGUMENT) {
  s16 NEAREST = 0x7FFF;
  Pos802F99C0 *FOUND = NULL;
  s32 i;
  Pos802F99C0 *OTHER;
  s16 STEPS;
  s8 X;
  s8 Y;
  s8 FROM_X;
  s8 FROM_Y;
  u8 IS_BETTER;

  for (i = 0; i < lbl_802F99C0.count; i++) {
    OTHER = (Pos802F99C0 *)KouhoListGet(&lbl_802F99C0, i);
    if (PLACE == OTHER) continue;
    X = OTHER->x;
    FROM_X = PLACE->x;
    if (FROM_X >= X) continue;
    Y = OTHER->y;
    FROM_Y = PLACE->y;
    STEPS = absolute(FROM_X - X) + (((s32)(PLACE->y) - (OTHER->y)) < 0 ? -((s32)FROM_Y - Y) : ((s32)FROM_Y - Y));
    if (NEAREST < STEPS) continue;
    if (FOUND != NULL && NEAREST == STEPS) {
      if (FOUND->x == (OTHER->x)) {
        IS_BETTER = FOUND->y < Y;
      } else {
        IS_BETTER = X < FOUND->x;
      }
      if (!IS_BETTER) continue;
    }
    NEAREST = STEPS;
    FOUND = OTHER;
  }
  PLACE->next = FOUND ? FOUND : PLACE;
  return FOUND != NULL;
}
