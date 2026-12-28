#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/map/visitor_obj.h"
#include "game/proto/unit_functions.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"

// lists a unit of the same army that has had its turn
void ChantVisitUnit(void *COLLECTOR, void *TARGET) {
  if (!ForceGetRelation((void *)((((Unit802BB9C4 *)(((VisitorObj *)COLLECTOR)->unit))->GROUP)), (void *)(((Unit802BB9C4 *)(TARGET))->GROUP)) &&
      ((((Unit802BB9C4 *)(TARGET))->FLAGS) & UNIT_ACTED)) {
    KouhoListAdd((List802F99C0 *)&lbl_802F99C0, (((Unit802BB9C4 *)(TARGET))->UX), (((Unit802BB9C4 *)(TARGET))->UY), (((Unit802BB9C4 *)(TARGET))->ID), 0);
  }
}
