#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/map_route.h"
#include "game/map/map_grids.h"
#include "game/proto/map_functions_apart.h"
#pragma use_lmw_stmw on
#include "game/system/database_tables.h"

#define CLOSED(STEP) ((STEP) << 4)

// the sides of a tile are open, but for those at the edge of the map
static inline u16 sides_of(Map802D49F8 *MAP, s8 X, s8 Y) {
  u16 SIDES;
  SIDES = X == 0 ? CLOSED(STEP_LEFT) : STEP_LEFT;
  SIDES |= Y == 0 ? CLOSED(STEP_UP) : STEP_UP;
  SIDES |= X == MAP->W - 1 ? CLOSED(STEP_RIGHT) : STEP_RIGHT;
  SIDES |= Y == MAP->H - 1 ? CLOSED(STEP_DOWN) : STEP_DOWN;
  return SIDES;
}

static inline void open_sides(Map802D49F8 *MAP) {
  s8 y;
  s8 x;
  for (y = 0; y < MAP->H; y++) {
    for (x = 0; x < MAP->W; x++) {
      MAP->SIDES[y * MAP802D49F8_STRIDE + x] = sides_of(MAP, x, y);
    }
  }
}

// works out for a new map which sides of its tiles are open, and on which tiles no unit can end its move
void MapInitSides(Map802D49F8 *MAP) {
  s32 y;
  s32 x;

  MAP->W = ((s16 *)MapGetCurrent())[0];
  MAP->H = ((s16 *)MapGetCurrent())[1];
  open_sides(MAP);
  // CLOSED for all four sides of every tile in the row above the map
  MemFillWords2(MAP->FLAGS_BORDER, 0xF000F0, 0x80);
  MapCloseSteepSides(MAP);
  for (y = lbl_802D49F8.MIN_Y; y <= lbl_802D49F8.MAX_Y - 1; y++) {
    for (x = lbl_802D49F8.MIN_X; x <= lbl_802D49F8.MAX_X - 1; x++) {
      MAP->NO_STOP[((s8)y << 6) + (s8)x] = PORT_BPTR(Tbl8037548CStats, TerrainGet(MAP->terrain[((s8)y << 6) + (s8)x])->STATS)->NO_STOP;
    }
  }
}
