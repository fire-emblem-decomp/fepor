#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"
#include "game/map/visitor_obj.h"
#include "game/map/target_list.h"

void KouhoListAdd(void *, s8, s8, s8, s8);

// lists a unit of the same army
void ArmyVisitUnit(void *COLLECTOR, Unit802BB9C4 *TARGET) {
  if (!ForceGetRelation(((Unit802BB9C4 *)((VisitorObj *)COLLECTOR)->unit)->GROUP, TARGET->GROUP)) {
    KouhoListAdd(&lbl_802F99C0, TARGET->X, TARGET->Y, *(s8 *)&TARGET->ID, 0);
  }
}
