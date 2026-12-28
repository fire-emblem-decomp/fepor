// the terrain of a map tile (Map802D49F8.terrain), a row of TerrainData. only the rows the code asks for are listed, named
// after the terrain's own name in the game data
#ifndef GAME_TERRAIN_IDS_H
#define GAME_TERRAIN_IDS_H

typedef enum TerrainId {
  // the gate of a castle
  TERRAIN_GATE = 0x9,
  // the hole a pitfall leaves
  TERRAIN_PIT = 0x16,
  // the three that give a step a sound and a trace of its own, TerrainSoftGround answers one of them
  TERRAIN_DESERT = 0x18,
  TERRAIN_SNOW,
  TERRAIN_SEA,
  TERRAIN_DOOR = 0x1C,
  TERRAIN_BREAKABLE_DOOR = 0x21,
  // the tiles of the chapter goals
  TERRAIN_SEIZE = 0x26,
  TERRAIN_ARRIVE,
  TERRAIN_ESCAPE,
  TERRAIN_DEFEND,
  TERRAIN_VISIT,
  // the two kinds of shooter
  TERRAIN_BALLISTA,
  TERRAIN_ONAGER,
  // the covers over the holes in a bridge
  TERRAIN_BRIDGE_COVER = 0x37,
  TERRAIN_ROWS = 0x4D
} TerrainId;

#endif
