#include "game/byte_pointer_vtbl.h"
#include "m2c/m2c_prelude.h"
#include "game/ai/steal_target_visitor.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/proto/kouho_selector.h"
#include "game/map/target_list.h"
#ifdef __MWERKS__

void MapVisitReachedTiles(void *v, s8 min);

// lists the filter's targets a unit can walk up to, with the tile to stand on. used by the thief and by a unit that takes an item
// from a friend
void AiStealListTargets(Unit802BB9C4 *UNIT, StealTargetPredicate PREDICATE) {
  StealTargetVisitor COLLECTOR;
  COLLECTOR.VT = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  COLLECTOR.UNIT = UNIT;
  COLLECTOR.VT = STATIC_VTABLE(lbl_802A01A0);
  COLLECTOR.PREDICATE = PREDICATE;
  KouhoListClear(&lbl_802F99C0);
  MapVisitReachedTiles(&COLLECTOR, 0);
}
#else
void AiStealListTargets(Unit802BB9C4 *UNIT, StealTargetPredicate PREDICATE) {
  port_steal_targets(UNIT, PREDICATE);
}
#endif
