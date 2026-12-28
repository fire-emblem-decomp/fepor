#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/debug_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/system_functions.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/proto/map_route.h"
#pragma use_lmw_stmw on
#include "game/system/database_tables.h"
#include "game/map/dispos_move.h"

// how many rings of tiles are tried around the wanted one
#define MOST_RINGS 16
#define COST_NONE 10000

// what it costs UNIT to come to a tile, 0 when it doesn't walk there, and -1 when it can't be put on it: outside the map or on the
// other side of its border, taken by a unit or one of the COUNT units of TAKEN, or a terrain where nobody is put
static inline s32 tile_cost(Unit802BB9C4 *UNIT, s32 X, s32 Y, u8 WALKS, s32 COUNT, Move801066E4 *TAKEN, u8 IN_BORDER) {
  Move801066E4 *OTHER = TAKEN;
  Unit802BB9C4 *STANDS;
  s32 i;
  u8 ID;

  if (X < 0 || Y < 0 || X >= lbl_802D49F8.W || Y >= lbl_802D49F8.H) {
    return -1;
  }
  if (MapIsInBorder(MapGetCurrent(), X, Y) != IN_BORDER) {
    return -1;
  }
  if (TAKEN != NULL) {
    for (i = 0; i < COUNT; i++) {
      if (OTHER->X == X && OTHER->Y == Y) {
        return -1;
      }
      OTHER++;
    }
  }
  if (PORT_BPTR(Tbl8037548CStats, TerrainGet(lbl_802D49F8.terrain[(s8)X + (s8)Y * 64])->STATS)->NO_STOP != 0) {
    return -1;
  }
  ID = lbl_802D49F8.units[(s8)X + (s8)Y * 64];
  STANDS = ID != 0 ? &lbl_802BB9C4[ID - 1] : NULL;
  if (UNIT != NULL && STANDS == UNIT) {
    return 0;
  }
  if (STANDS != NULL) {
    return -1;
  }
  if (lbl_802D49F8.HIDDEN[(s8)X + (s8)Y * 64] != 0) {
    return -1;
  }
  if (WALKS) {
    return lbl_802D49F8.TAIL.DIST[(s8)X + (s8)Y * 64];
  }
  return 0;
}

// remembers the tile when it is the cheapest one so far
#define TRY_TILE(COST) \
  COST = tile_cost(UNIT, X, Y, WALKS, COUNT, TAKEN, IN_BORDER); \
  if (COST >= 0 && COST < BEST) { \
    BEST = COST; \
    BEST_X = X; \
    BEST_Y = Y; \
  }

// finds the tile for a unit that is to stand on or near a place, the cheapest one of the first ring around it that has any.
// a unit that WALKS gets the tile written back and the steps to it, 0 if it stands there already or no tile is free
sptr UnitFindFreeTile(Unit802BB9C4 *UNIT, s8 *TILE_X, s8 *TILE_Y, u8 WALKS, s32 COUNT, Move801066E4 *TAKEN) {
  s32 X;
  s32 Y;
  s32 RING;
  s32 BEST_X;
  s32 BEST_Y;
  s32 BEST;
  s32 COST;
  s32 i;
  u8 IN_BORDER;

  X = *TILE_X;
  Y = *TILE_Y;
  if (MapIsUnderRoof(MapGetCurrent(), X, Y)) {
    return 0;
  }
  IN_BORDER = MapIsInBorder(MapGetCurrent(), X, Y);
  if (WALKS && UNIT != NULL) {
    UnitMeasureMap(UNIT);
  }
  if (tile_cost(UNIT, X, Y, WALKS, 0, NULL, IN_BORDER) < 0) {
    RING = 0;
    do {
      BEST_X = -1;
      BEST_Y = -1;
      BEST = COST_NONE;
      RING++;
      // a ring is a diamond, walked from its top to the left, the bottom, the right and back
      Y--;
      for (i = 0; i < RING; i++, X--, Y++) {
        TRY_TILE(COST)
      }
      for (i = 0; i < RING; i++, X++, Y++) {
        TRY_TILE(COST)
      }
      for (i = 0; i < RING; i++, X++, Y--) {
        TRY_TILE(COST)
      }
      for (i = 0; i < RING; i++, X--, Y--) {
        TRY_TILE(COST)
      }
      if (BEST != COST_NONE) {
        X = BEST_X;
        Y = BEST_Y;
        goto found;
      }
    } while (RING < MOST_RINGS);
    ConsoleSetHidden(0);
    MapRouteClear((u8 *)&lbl_802D49F8);
    goto end;
  }
found:
  if (!WALKS) {
    return 0;
  }
  *TILE_X = X;
  *TILE_Y = Y;
  if (X != UNIT->X || Y != UNIT->Y) {
    return (sptr)MapRouteMakeTo((u8 *)&lbl_802D49F8, (s8)X, (s8)Y);
  }
end:
  MapRouteClear((u8 *)&lbl_802D49F8);
  return 0;
}
