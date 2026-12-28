#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/map/visitor_obj.h"
#include "game/proto/unit_functions.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"

// lists a friend that is in any state
void RestVisitUnit(VisitorObj *COLLECTOR, Unit802BB9C4 *TARGET) {
  if (ForceGetRelation(((Unit802BB9C4 *)COLLECTOR->unit)->GROUP, TARGET->GROUP) != RELATION_HOSTILE
      && UnitStatesHasAny(&TARGET->ST)) {
    KouhoListAdd(&lbl_802F99C0, TARGET->UX, TARGET->UY, TARGET->ID, 0);
  }
}
