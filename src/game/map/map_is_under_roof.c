#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/current_map.h"

static inline u8 can_open(Ent8037554C *BUILDING) {
  if (BUILDING->INFO->FLAGS & BUILDING_GROUND) return 0;
  if (BUILDING->INFO->FLAGS & BUILDING_ROOF) return 1;
  if (BUILDING->INFO->FLAGS & BUILDING_DOOR) return 1;
  return 0;
}

static inline u8 is_floor(Ent8037554C *BUILDING) {
  if (BUILDING->INFO->FLAGS & BUILDING_GROUND) return 0;
  if (BUILDING->INFO->FLAGS & BUILDING_ROOF_IS_FLOOR) return 1;
  return 0;
}

static inline u8 is_closed(Ent8037554C *BUILDING) {
  return (BUILDING->FLAGS & (BUILDING_IS_HIDDEN | BUILDING_IS_OPEN)) == 0;
}

// whether a tile lies under a roof or a door that is closed, where nothing on it can be seen
u8 MapIsUnderRoof(Obj8037554C *MAP, s32 X, s32 Y) {
  s32 i;
  Ent8037554C *BUILDING;
  if (!(MAP->FLAGS & MAP_HAS_ROOFS)) {
    return 0;
  }
  BUILDING = MAP->BUILDINGS;
  for (i = 0; i < MAP->COUNT; i++, BUILDING++) {
    if (can_open(BUILDING) && !is_floor(BUILDING) && (is_closed(BUILDING) & 0xFF)) {
      s32 MIN_X = BUILDING->X0;
      s32 MIN_Y = BUILDING->Y0;
      s32 MAX_X = BUILDING->X1;
      s32 MAX_Y = BUILDING->Y1;
      if (X >= MIN_X && X <= MAX_X && Y >= MIN_Y && Y <= MAX_Y) {
        return 1;
      }
    }
  }
  return 0;
}
