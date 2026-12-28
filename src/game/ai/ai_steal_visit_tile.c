#include "m2c/m2c_prelude.h"
#include "game/map/map_grids.h"
#ifndef __MWERKS__
#pragma cplusplus on
#include "game/proto/map_functions.h"
#else
void MapVisitUnitsAround(void *, s8, s8);
#endif
#include "game/ai/steal_target_visitor.h"

// looks at the four neighbours of a tile the thief can stop on: nobody else stands there and it is no pitfall the thief
// knows about
void AiStealVisitTile(StealTargetVisitor *VISITOR, s8 X, s8 Y) {
  Map802D49F8 *MAP = &lbl_802D49F8;
  u8 ID;

  if (*(MAP->NO_STOP + X + Y * 0x40) == 0) {
    if (!(VISITOR->UNIT->FLAGS2 & UNIT_AI_KNOWS_HOLES) || !(*(MAP->HIDDEN + X + Y * 0x40) & HIDDEN_PITFALL)) {
      VISITOR->X = X;
      VISITOR->Y = Y;
      ID = *(MAP->units + X + Y * 0x40);
      if (ID == 0 || ID == VISITOR->UNIT->ID) {
        MapVisitUnitsAround(VISITOR, X, Y);
      }
    }
  }
}
