#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/terrain_hashes.h"
#include "game/map/terrain_ids.h"

// the row of a terrain by its name, by the hashes alone. both of the rows that are a door as well answer TERRAIN_DOOR
u8 TerrainFindByName(u8 *NAME) {
  u32 HASH = 0;
  s32 i;
  u8 LETTER;
  while ((s8)(LETTER = *NAME) != 0) {
    HASH += LETTER;
    NAME++;
    HASH <<= 4;
  }
  for (i = 0; i < TERRAIN_ROWS; i++) {
    if (HASH == TerrainHashes[i]) {
      switch (i) {
      case TERRAIN_GATE:
      case TERRAIN_BREAKABLE_DOOR:
        return TERRAIN_DOOR;
      default:
        return i;
      }
    }
  }
  return 0;
}
