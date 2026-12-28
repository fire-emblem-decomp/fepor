#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/system_functions.h"
#include "game/system/database_tables.h"
#include "game/map/terrain_hashes.h"
#include "game/map/terrain_ids.h"

static inline s32 hash_name(u8 *NAME) {
  s32 HASH = 0;
  while ((s8)*NAME != 0) {
    HASH += *NAME;
    NAME++;
    HASH <<= 4;
  }
  return HASH;
}

// hashes the names of all terrains, for TerrainFindByName
void TerrainHashNames(void) {
  Tbl8037548C *TERRAIN;
  s32 i;

  TERRAIN = TerrainGet(0);
  for (i = 0; i < TERRAIN_ROWS; i++, TERRAIN++) {
    TerrainHashes[i] = hash_name((u8 *)PORT_BPTR(char, TERRAIN->NAME));
  }
}
