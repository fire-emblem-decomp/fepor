#ifndef GAME_MAP_STRINGS_H
#define GAME_MAP_STRINGS_H

// the strings of the map code by their place in the native pool, MAP_STRING(MAP_CMP) is "map.cmp". the names that end in _B
// are those of a battle ground
typedef enum PoolName80273420 {
  POOL_E_BUILD_ANIM = 0xCE,
  POOL_E_BUILD_ROTATION = 0xDA,
  POOL_E_BUILD_COLOR = 0xEA,
  POOL_E_BUILD_FLASH = 0xF7,
  POOL_COMMON_CMP = 0x112,
  POOL_DISPOS_CMP = 0x122,
  POOL_DISPOS_C = 0x12D,
  POOL_DISPOS_N = 0x13A,
  POOL_DISPOS_H = 0x147,
  POOL_DISPOS_M = 0x154,
  POOL_MAP_CMP = 0x161,
  POOL_MAP_BIN = 0x169,
  POOL_MAPCAPACITY = 0x171,
  POOL_MAPEXTRA = 0x17D,
  POOL_MAPBUILDDESC = 0x186,
  POOL_SKELETON_SUFFIX = 0x193,
  POOL_MODEL_SUFFIX = 0x196,
  POOL_TEXPACK = 0x19A,
  POOL_TEXTURE_SUFFIX = 0x1A2,
  POOL_ANIMATION_SUFFIX = 0x1A7,
  POOL_MAPBUILDINST = 0x1AB,
  POOL_MAPLIGHT = 0x1B8,
  POOL_MAPFOG = 0x1C1,
  POOL_MAPGRID = 0x1C8,
  POOL_BF_CMP = 0x1D0,
  POOL_MAPCAPACITY_B = 0x1D7,
  POOL_MAPEXTRA_B = 0x1E4,
  POOL_MAPBUILDDESC_B = 0x1EE,
  POOL_MAPBUILDINST_B = 0x1FC,
  POOL_MAPLIGHT_B = 0x20A,
  POOL_MAPFOG_B = 0x214,
  POOL_COMMON_TPL = 0x21C,
  POOL_LOG_LOAD_TIME = 0x22C,
  POOL_EMPTY = 0x245,
  POOL_LOG_GRID_SIZE = 0x2BF
} PoolName80273420;

// the native pool is declared in map_pool.h, only MapLoadFiles needs it volatile
#ifdef __MWERKS__
#define MAP_STRING(NAME) ((char *)lbl_80273420 + POOL_##NAME)
#else
PORT_C_BEGIN
#include "game/map/map_unload_pool.h"
PORT_C_END
#define MAP_STRING(NAME) (lbl_80273524 + (POOL_##NAME - 0x104))
#endif

#endif
