#ifndef GAME_MAP_NEIGHBORS_H
#define GAME_MAP_NEIGHBORS_H

#include "game/map/map_grids.h"

#ifdef __MWERKS__
#define MAP_NEIGHBOR_ROW(Y) ((s8)(Y) << 6)
#define map_neighbor_distance(MAP, CELL) ((MAP)->TAIL.DIST[CELL])
#else
#define MAP_NEIGHBOR_ROW(Y) ((s8)(Y) * 64)

static inline s16 map_neighbor_distance(const Map802D49F8 *MAP, s32 CELL) {
  if ((u32)CELL >= sizeof(MAP->MOVE_STEPS) / sizeof(s16)) {
    const u8 *STORAGE = (const u8 *)MAP;
    s32 OFFSET;
    s16 VALUE;
    if (MAP->TAIL.DIST == MAP->MOVE_STEPS) {
      OFFSET = PORT_OFFSET(Map802D49F8, MOVE_STEPS);
    } else if (MAP->TAIL.DIST == MAP->PATH_STEPS) {
      OFFSET = PORT_OFFSET(Map802D49F8, PATH_STEPS);
    } else {
      return MAP->TAIL.DIST[CELL];
    }
    STORAGE += OFFSET + CELL * (s32)sizeof(VALUE);
    ((u8 *)&VALUE)[0] = STORAGE[0];
    ((u8 *)&VALUE)[1] = STORAGE[1];
    return VALUE;
  }
  return MAP->TAIL.DIST[CELL];
}

#endif

#endif
