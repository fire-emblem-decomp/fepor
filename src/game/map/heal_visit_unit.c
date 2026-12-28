#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/map/visitor_obj.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"

// lists a hurt friend
void HealVisitUnit(void *COLLECTOR, void *TARGET) {
  s8 HP;
  if (ForceGetRelation((((Unit802BB9C4 *)(((VisitorObj *)COLLECTOR)->unit))->GROUP), (((Unit802BB9C4 *)(TARGET))->GROUP)) == RELATION_HOSTILE) {
    return;
  }
  HP = (((Unit802BB9C4 *)(TARGET))->HP);
  if (HP != UnitGetMaxHP(TARGET)) {
    KouhoListAdd(&lbl_802F99C0, (((Unit802BB9C4 *)(TARGET))->UX), (((Unit802BB9C4 *)(TARGET))->UY), (((Unit802BB9C4 *)(TARGET))->ID), 0);
  }
}
