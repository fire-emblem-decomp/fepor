#include "m2c/m2c_prelude.h"
#include "game/ai/steal_target_predicate.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/proto/ai_functions.h"
#include "game/proto/kouho_selector.h"
#include "game/map/target_list.h"
#include "game/proto/shove_tile_visitor.h"
#ifdef __MWERKS__
extern u8 lbl_80298A58[];

void MapVisitReachedTiles(void *v, s8 min);

// lists the tiles a unit can shove one of the filter's targets from
void AiListShoveTiles(void *SUBJECT, StealTargetPredicate FILTER) {
  Mover801039D8 COLLECTOR;
  COLLECTOR.VT = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  COLLECTOR.UNIT = SUBJECT;
  COLLECTOR.VT = VTABLE_ADDRESS8028EBB8(lbl_80298A58);
  COLLECTOR.CHECK = FILTER;
  KouhoListClear(&lbl_802F99C0);
  MapVisitReachedTiles(&COLLECTOR, 0);
}
#endif
#ifndef __MWERKS__
#pragma cplusplus on
#include "game/proto/map_functions.h"

void Mover801039D8::visit(void *TARGET) {
  AiShoveVisitUnit(this, static_cast<Unit802BB9C4 *>(TARGET));
}

void Mover801039D8::v1(s8 CELL_X, s8 CELL_Y) {
  AiShoveVisitTile(this, CELL_X, CELL_Y);
}

void AiListShoveTiles(void *SUBJECT, StealTargetPredicate FILTER) {
  Mover801039D8 COLLECTOR;
  COLLECTOR.UNIT = static_cast<Unit802BB9C4 *>(SUBJECT);
  COLLECTOR.CHECK = FILTER;
  KouhoListClear(&lbl_802F99C0);
  MapVisitReachedTiles(&COLLECTOR, 0);
}
#endif
