#include "m2c/m2c_prelude.h"
#include "game/map/target_list.h"
#include "game/unit/unit_record.h"
#include "game/proto/kouho_selector.h"
#include "game/proto/unit_has_no_items.h"
#pragma push
#pragma cplusplus on
#include "game/proto/unit_has_no_items.h"
#ifdef __MWERKS__
struct TradeCollector {
  virtual void visit(Unit802BB9C4 *);
  Unit802BB9C4 *UNIT;
};
extern "C" {

#pragma push
// the original keeps these copies in their own registers, copy propagation would fold them
#pragma opt_propagation off
// lists a unit to trade with: of the same army, and one of the two has to have something. the unit it carries is asked as well
void TradeVisitUnit(TradeCollector *COLLECTOR, Unit802BB9C4 *NEIGHBOUR) {
  Unit802BB9C4 *UNIT = COLLECTOR->UNIT;
  Unit802BB9C4Group *GROUP = UNIT->GROUP;
  if (NEIGHBOUR->GROUP == GROUP && (!UnitHasNoItems(UNIT) || !UnitHasNoItems(NEIGHBOUR))) {
    KouhoListAdd(&lbl_802F99C0, NEIGHBOUR->UX, NEIGHBOUR->UY, NEIGHBOUR->ID, 0);
  }
  if (NEIGHBOUR->FLAGS & UNIT_CARRIES) {
    COLLECTOR->visit(NEIGHBOUR->LINK);
  }
}
#pragma pop
}
#endif
#include "game/proto/trade_visit_unit.h"
#ifndef __MWERKS__

extern "C" void TradeVisitUnit(Unit802BB9C4 *UNIT, Unit802BB9C4 *NEIGHBOUR) {
  if (NEIGHBOUR->GROUP == UNIT->GROUP && (!UnitHasNoItems(UNIT) || !UnitHasNoItems(NEIGHBOUR))) {
    KouhoListAdd(&lbl_802F99C0, NEIGHBOUR->UX, NEIGHBOUR->UY, NEIGHBOUR->ID, 0);
  }
  if (NEIGHBOUR->FLAGS & UNIT_CARRIES) {
    TradeVisitUnit(UNIT, NEIGHBOUR->LINK);
  }
}
#endif
#pragma pop
