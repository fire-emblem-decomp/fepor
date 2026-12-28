#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/map_grids.h"
#pragma cplusplus on
#include "game/proto/map_functions.h"
#include "game/map/visitor.h"
#pragma use_lmw_stmw on

extern "C" {

// visits every tile the last search reached in at least MIN_STEPS steps
void MapVisitReachedTiles(Visitor *VISITOR, s8 MIN_STEPS) {
  s8 Y;
  s8 X;

  for (Y = 0; Y < lbl_802D49F8.H; Y++) {
    for (X = 0; X < lbl_802D49F8.W; X++) {
      if (lbl_802D49F8.TAIL.DIST[Y * 64 + X] >= MIN_STEPS) {
        VISITOR->v1(X, Y);
      }
    }
  }
}
}

#include "game/proto/kouho_selector.h"
#ifndef __MWERKS__
#include "game/ai/steal_target_visitor.h"
#include "game/map/target_list.h"

void StealTargetVisitor::visit(void *TARGET) {
  AiStealVisitUnit(this, static_cast<Unit802BB9C4 *>(TARGET));
}

void StealTargetVisitor::v1(s8 CELL_X, s8 CELL_Y) {
  AiStealVisitTile(this, CELL_X, CELL_Y);
}

void port_steal_targets(Unit802BB9C4 *UNIT, StealTargetPredicate PREDICATE) {
  StealTargetVisitor VISITOR;
  VISITOR.UNIT = UNIT;
  VISITOR.PREDICATE = PREDICATE;
  KouhoListClear(&lbl_802F99C0);
  MapVisitReachedTiles(&VISITOR, 0);
}
#endif
