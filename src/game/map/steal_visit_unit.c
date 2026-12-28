#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/map/visitor_obj.h"
#include "game/proto/unit_functions.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"

u8 UnitHasNoItems(void *);

// lists an enemy that is slower than the thief and has something in its bag
void StealVisitUnit(VisitorObj *COLLECTOR, Unit802BB9C4 *TARGET) {
  if (ForceGetRelation(((Unit802BB9C4 *)COLLECTOR->unit)->GROUP, TARGET->GROUP) == RELATION_HOSTILE &&
      (u8)UnitIsFasterThan(COLLECTOR->unit, TARGET) && !UnitHasNoItems(TARGET)) {
    KouhoListAdd(&lbl_802F99C0, TARGET->UX, TARGET->UY, TARGET->ID, 0);
  }
}
