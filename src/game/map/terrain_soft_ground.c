#include "m2c/m2c_prelude.h"
#include "game/map/terrain_ids.h"
#include "game/proto/terrain_soft_ground.h"

// which of the three terrains that are soft under a foot this one goes with, 0 for none
s32 TerrainSoftGround(s32 TERRAIN) {
  switch (TERRAIN) {
  case 0xA:
  case TERRAIN_SEA:
  case 0x23:
  case 0x25:
    return TERRAIN_SEA;
  case TERRAIN_DESERT:
  case 0x22:
  case 0x33:
  case 0x3B:
  case 0x3C:
  case 0x4C:
    return TERRAIN_DESERT;
  case TERRAIN_SNOW:
  case 0x32:
  case 0x38:
  case 0x39:
  case 0x3A:
    return TERRAIN_SNOW;
  }
  return 0;
}
