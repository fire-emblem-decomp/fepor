#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/map_grids.h"
#pragma cplusplus on
#include "game/proto/map_functions.h"
#pragma use_lmw_stmw on
#include "game/map/visitor.h"

extern "C" {

// visits the four tiles around one, walls or not
void MapVisitTilesAround(Visitor *VISITOR, s8 X, s8 Y) {
  s32 AT_Y = Y;
  s32 NEXT;
  if ((NEXT = AT_Y - 1) >= 0) {
    VISITOR->v1(X, NEXT);
  }
  s32 AT_X = X;
  if ((NEXT = AT_X + 1) < lbl_802D49F8.W) {
    VISITOR->v1(NEXT, Y);
  }
  if ((NEXT = AT_Y + 1) < lbl_802D49F8.H) {
    VISITOR->v1(X, NEXT);
  }
  if ((NEXT = AT_X - 1) >= 0) {
    VISITOR->v1(NEXT, Y);
  }
}
}
