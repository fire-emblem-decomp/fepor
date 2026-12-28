#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/database_tables.h"

// a kind of terrain (TerrainData), by the number in the map's terrain grid
Tbl8037548C *TerrainGet(u8 TERRAIN) {
  return &lbl_8037548C[TERRAIN];
}
