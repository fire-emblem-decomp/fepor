#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/map_route.h"
#include "game/proto/map_buildings.h"
#include "game/map/map_record_names.h"
#include "game/map/map_grids.h"
typedef struct {
  s16 W;
  s16 H;
} MapSize;

// takes the size of a map that was loaded and where its border ends, and empties the grid of the units
void MapInitSize(Map802D49F8 *MAP) {
  MapSize *SIZE;

  SIZE = MapGetCurrent();
  MAP->W = SIZE->W;
  MAP->H = SIZE->H;
  MAP->MIN_X = MapGetBorder(SIZE);
  MAP->MAX_X = MAP->W - (s32)MapGetBorder(SIZE);
  MAP->MIN_Y = MapGetBorder(SIZE);
  MAP->MAX_Y = MAP->H - (s32)MapGetBorder(SIZE);
  MAP->TAIL.DIST = MAP->MOVE_STEPS;
  MapFillGrid(MAP, MAP_GRID_UNITS, 0);
  MapUpdateHeights((Hdr_80044618 *)SIZE, 1);
}
