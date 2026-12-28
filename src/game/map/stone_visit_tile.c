#include "m2c/m2c_prelude.h"
#include "game/map/map_grids.h"
#include "game/map/target_list.h"
void KouhoListAdd(void *, s8, s8, u8, s8);

static inline u32 is_set(u32 VALUE) {
  return (-VALUE | VALUE) >> 31;
}

// lists the unit on a tile next to the one a stone lands on, with a 2
void StoneVisitTile(void *COLLECTOR, s8 X, s8 Y) {
  u8 ID = lbl_802D49F8.units[X + (Y << 6)];

  if (is_set(ID)) {
    KouhoListAdd(&lbl_802F99C0, X, Y, ID, 2);
  }
}
