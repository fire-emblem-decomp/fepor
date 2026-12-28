#ifndef GAME_TERRAIN_HASHES_H
#define GAME_TERRAIN_HASHES_H

// bss table at 0x802FA888 (address-based name): one name hash per entry of the TerrainGet table,
// filled by TerrainHashNames and searched by TerrainFindByName
#define HASH_802FA888_COUNT 0x4D

extern u32 TerrainHashes[HASH_802FA888_COUNT];

#endif
