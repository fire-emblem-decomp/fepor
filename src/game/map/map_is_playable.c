#include "m2c/m2c_prelude.h"
#include "game/map/map_grids.h"
#include "game/proto/map_is_playable.h"

// whether a tile is on the part of the map that is played on
u8 MapIsPlayable(void *arg0, s8 X, s8 Y) {
  const Map802D49F8 *MAP = (const Map802D49F8 *)arg0;
  if (X < MAP->MIN_X) {
    return 0;
  }
  if (X >= MAP->MAX_X) {
    return 0;
  }
  if (Y < MAP->MIN_Y) {
    return 0;
  }
  return Y < MAP->MAX_Y;
}
