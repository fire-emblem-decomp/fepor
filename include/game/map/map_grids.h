#ifndef GAME_MAP_GRIDS_H
#define GAME_MAP_GRIDS_H

// the map object at 0x802D49F8 (address-based name, size 0x24EF0). the grids are 64x64 cells indexed
// (y << 6) + x, the s16 ones have a border row ahead of them. one shared type keeps direct field
// reads when several files are merged into one tu (a cast through a pointer reads differently)
// field names come from what the code does, the unions are still unnamed by meaning
#include "game/map/terrain_ids.h"

// cells per row of the 64 by 64 grids
#define MAP802D49F8_STRIDE 64

// the grids MapFillGrid fills, MapUseOwnGrid lets the searches write into one of the first two distance grids
typedef enum MapGridId {
  MAP_GRID_UNITS,
  MAP_GRID_TERRAIN,
  MAP_GRID_SIGHT,
  MAP_GRID_HIDDEN,
  MAP_GRID_MOVE = 5,
  MAP_GRID_COST,
  MAP_GRID_DANGER,
  MAP_GRID_REACH,
  MAP_GRID_THREAT,
  // the grid TAIL.DIST points to
  MAP_GRID_CURRENT = 11
} MapGridId;

// the steps of a route, also the bits in a tile's flags of the sides that are open to a unit on foot. the flags hold the four
// sides three times more: times 16 closed to fliers as well, times 256 no hindrance for a weapon, times 4096 closed to weapons
#define STEP_LEFT 0x1
#define STEP_RIGHT 0x2
#define STEP_DOWN 0x4
#define STEP_UP 0x8
// ends a route and a search queue
#define STEP_END 0x10
// the queue entry a search starts with
#define STEP_START 0x20

// the bits of a HIDDEN tile
#define HIDDEN_ENEMY 0x1
#define HIDDEN_PITFALL 0x2

// the bits of a THREAT tile: an enemy whose reach is marked gets there, and above the lowest four bits which of the 16
// pictures with edges it has
#define THREAT_MARKED 0x2000
#define THREAT_PICTURE(TILE) ((TILE) >> 4 & 0xF)

// the four corner heights of a cell
typedef struct Map802D49F8Tile {
  s16 V[4];
} Map802D49F8Tile;

// a path search queue entry. X is read as unsigned in one search and signed in the other
typedef struct Map802D49F8Ent {
  union {
    s8 X;
    u8 UX;
  };
  u8 Y;
  u8 DIR;
  u8 PAD;
  u16 COST;
} Map802D49F8Ent;

// the part from 0x10000 is its own type because some code takes &TAIL as a base pointer
typedef struct Map802D49F8Tail {
  u8 PAD_10000[0x218E];
  // the tiles in reach of the enemies the player marked, with the edges to draw (MapUpdateThreat)
  u16 THREAT[64 * 64];
  u8 PAD_1418E[2];
  // the distance grid the searches fill
  s16 *DIST;
  // the last route, STEP values up to STEP_END
  u8 PATH[0x80];
  // the terrain cost table, one caller reads it unsigned
  union {
    s16 TERRAIN_COST[(0x142D4 - 0x14214) / 2];
    u16 TERRAIN_COST_U[(0x142D4 - 0x14214) / 2];
  };
  // flat and per cell views of the same height grids: the ground units stand on, and the one the cursor lies on
  union {
    s16 UNIT_HEIGHT[0x4000];
    Map802D49F8Tile UNIT_TILES[64 * 64];
  };
  f32 SCALE;
  union {
    s16 CURSOR_HEIGHT[0x4000];
    Map802D49F8Tile CURSOR_TILES[64 * 64];
  };
  // a search goes over one queue while it fills the other, CUR and NEXT are the places in the two
  Map802D49F8Ent BUF[2][0x100];
  Map802D49F8Ent *CUR;
  Map802D49F8Ent *NEXT;
  u8 IDX;
  u8 COUNT;
  // the furthest a search goes
  u16 LIMIT;
  // the settings of a search: the factions that block the way (MapSetBlockingArmies), what the unit moves through (written only),
  // the nearest tile a weapon reaches and whether the mover flies
  u8 BLOCKS[4];
  u8 PASSES;
  u8 MIN_RANGE;
  u8 FLIES;
  u8 PAD_24EEB[5];
} Map802D49F8Tail;

typedef struct Map802D49F8 {
  s32 W;
  s32 H;
  s8 MIN_X, MIN_Y, MAX_X, MAX_Y;
  // set when TAIL.PATH got a route to a tile, cleared by the next search
  u8 ROUTE_MADE;
  u8 units[64 * 64];
  u8 terrain[64 * 64];
  // 1 where the player sees the map, all of it without fog
  u8 SIGHT[64 * 64];
  // what the player does not know of yet: an enemy in the fog and a pitfall (the HIDDEN bits)
  u8 HIDDEN[64 * 64];
  u8 PAD_400D;
  // the row before the first one of flags, all sides closed
  u8 FLAGS_BORDER[0x80];
  u16 SIDES[64 * 64];
  u8 PAD_608E[0x610E - 0x608E];
  s16 MOVE_STEPS[64 * 64];
  u8 PAD_810E[0x818E - 0x810E];
  s16 PATH_STEPS[64 * 64];
  u16 danger[64 * 64];
  u16 REACH[64 * 64];
  s8 NO_STOP[64 * 64];
  u8 PAD_F18E[0x10000 - 0xF18E];
  Map802D49F8Tail TAIL;
} Map802D49F8;

PORT_C_BEGIN
extern Map802D49F8 lbl_802D49F8;
PORT_C_END

// layout check, a negative array size is a compile error
#define MAP802D49F8_OFF(F) PORT_OFFSET(Map802D49F8, F)
PORT_LAYOUT(Map802D49F8_layout_check,
  (sizeof(Map802D49F8) == 0x24EF0 && MAP802D49F8_OFF(units) == 0xD && MAP802D49F8_OFF(terrain) == 0x100D &&
  MAP802D49F8_OFF(SIDES) == 0x408E && MAP802D49F8_OFF(MOVE_STEPS) == 0x610E && MAP802D49F8_OFF(PATH_STEPS) == 0x818E &&
  MAP802D49F8_OFF(REACH) == 0xC18E && MAP802D49F8_OFF(NO_STOP) == 0xE18E && MAP802D49F8_OFF(TAIL.DIST) == 0x14190 &&
  MAP802D49F8_OFF(TAIL.CURSOR_TILES) == 0x1C2D8 && MAP802D49F8_OFF(TAIL.BUF) == 0x242D8 &&
  MAP802D49F8_OFF(TAIL.BLOCKS) == 0x24EE4))

#endif
