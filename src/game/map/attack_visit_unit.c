#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"
#include "game/unit/unit_record.h"
#include "game/map/visitor_obj.h"

// lists an enemy
void AttackVisitUnit(VisitorObj *COLLECTOR, Unit802BB9C4 *TARGET) {
  Unit802BB9C4 *OWNER = (Unit802BB9C4 *)COLLECTOR->unit;
  if (ForceGetRelation(OWNER->GROUP, TARGET->GROUP) == RELATION_HOSTILE) {
    KouhoListAdd(&lbl_802F99C0, TARGET->UX, TARGET->UY, TARGET->ID, 0);
  }
}
