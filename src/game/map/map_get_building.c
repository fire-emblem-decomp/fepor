#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/building_helpers.h"

// the building on a tile, not the ground or something that floats
Ent8037554C *MapGetBuilding(Obj8037554C *MAP, s32 X, s32 Y) {
  s32 i;
  s32 OFFSET;
  Ent8037554C *BUILDING;
  Ent8037554C *BUILDINGS;

  for (i = MAP->COUNT - 1, OFFSET = i * sizeof(Ent8037554C); i >= 0; OFFSET -= sizeof(Ent8037554C), i--) {
    BUILDINGS = MAP->BUILDINGS;
    BUILDING = (Ent8037554C *)((u8 *)BUILDINGS + OFFSET);
    if (!(BUILDING->INFO->FLAGS & (BUILDING_GROUND | BUILDING_FLOATS)) && building_covers(BUILDING, X, Y)) {
      return &BUILDINGS[i];
    }
  }
  return NULL;
}
