#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/current_map.h"

// whether a building has an animation that can be played, not one that always runs
u8 BuildHasAnim(u8 *BUILDING) {
  u32 KIND = ((Ent8037554C *)BUILDING)->INFO->FLAGS;
  if (KIND & BUILDING_LOOPS) {
    return 0;
  }
  return (KIND & BUILDING_ANIMATED) != 0;
}
