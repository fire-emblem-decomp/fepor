#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"
#include "game/map/mind_record.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"

#include "game/ai/ai_rock_visitor.h"

// puts a unit in the way of a rock on the list: every friend, and the enemies the filter wants
void AiRockVisitUnit(Cb80298698 *COLLECTOR, u8 *TARGET) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)TARGET;
  if (ForceGetRelation(lbl_802F99A8.UNIT->GROUP, UNIT->GROUP) != RELATION_HOSTILE || (u8)COLLECTOR->check((Unit802BB9C4 *)TARGET)) {
    KouhoListAdd(&lbl_802F99C0, UNIT->UX, UNIT->UY, UNIT->ID, 0);
  }
}
