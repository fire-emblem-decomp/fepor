#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/map/visitor_obj.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"
#include "game/proto/unit_functions.h"

// lists a unit of the same army that carries somebody this one can carry, with the passenger's id
void TakeVisitUnit(void *COLLECTOR, Unit802BB9C4 *TARGET) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)((VisitorObj *)COLLECTOR)->unit;
  if (UNIT->GROUP == TARGET->GROUP && (TARGET->FLAGS & UNIT_CARRIES) && !(TARGET->FLAGS & UNIT_KEEPS_PASSENGER) && (u8)UnitCanCarry(UNIT, TARGET->LINK)) {
    KouhoListAdd(&lbl_802F99C0, TARGET->UX, TARGET->UY, TARGET->ID, TARGET->LINK->ID);
  }
}
