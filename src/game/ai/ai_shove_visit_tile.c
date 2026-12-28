#include "m2c/m2c_prelude.h"
#include "game/map/map_grids.h"
#include "game/proto/shove_tile_visitor.h"
#ifdef __MWERKS__
void MapVisitUnitsAround(void *, s8, s8);
#else
#pragma cplusplus on
#include "game/proto/map_functions.h"
#endif

// looks at the neighbours of a tile the unit can stop on: nobody else stands there and it is no pitfall the unit knows
// about
void AiShoveVisitTile(Mover801039D8 *COLLECTOR, s8 X, s8 Y) {
  u8 ID;
  Map802D49F8 *MAP; MAP = &lbl_802D49F8;

  if (MAP->NO_STOP[X + Y * 64] != 0) {
    return;
  }
  if ((COLLECTOR->UNIT->FLAGS2 & UNIT_AI_KNOWS_HOLES) && (MAP->HIDDEN[X + Y * 64] & HIDDEN_PITFALL)) {
    return;
  }
  COLLECTOR->X = X;
  COLLECTOR->Y = Y;
  ID = MAP->units[X + Y * 64];
  if (ID != 0 && ID != COLLECTOR->UNIT->ID) {
    return;
  }
  MapVisitUnitsAround(COLLECTOR, X, Y);
}
