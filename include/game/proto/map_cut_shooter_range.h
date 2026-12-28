// a function with a header of its own, as other files declare it another way or have types it needs, see tools/proto_apart.tsv
// (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_MAP_CUT_SHOOTER_RANGE_H
#define INCLUDE_GAME_PROTO_MAP_CUT_SHOOTER_RANGE_H
#include "m2c/port.h"
#include "game/map/map_grids.h"
#ifdef __cplusplus
extern "C" {
#endif
void MapCutShooterRange(Map802D49F8 *MAP, s8 SHOOTER_X, s8 SHOOTER_Y, u8 FACING);
#ifdef __cplusplus
}
#endif
#endif
