#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/map/visitor_obj.h"
#include "game/proto/unit_functions.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"

// lists a unit of the same army that can carry the passenger, with the passenger's id
void GiveVisitUnit(void *COLLECTOR, void *TARGET) {
  void *UNIT;

  UNIT = ((VisitorObj *)COLLECTOR)->unit;
  if (((((Unit802BB9C4 *)(UNIT))->GROUP) == (((Unit802BB9C4 *)(TARGET))->GROUP)) && !((((Unit802BB9C4 *)(TARGET))->FLAGS) & (UNIT_CARRIES | UNIT_CARRIED)) && ((u8)UnitCanCarry(TARGET, (((Unit802BB9C4 *)(UNIT))->LINK)) != 0)) {
    KouhoListAdd(&lbl_802F99C0, (((Unit802BB9C4 *)(TARGET))->UX), (((Unit802BB9C4 *)(TARGET))->UY), (((Unit802BB9C4 *)(TARGET))->ID), (((Unit802BB9C4 *)((((Unit802BB9C4 *)(((VisitorObj *)COLLECTOR)->unit))->LINK)))->ID));
  }
}
