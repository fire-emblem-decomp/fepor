#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/map/visitor_obj.h"
#include "game/proto/item.h"
#include "game/proto/unit_functions.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"
#include "game/proto/unit_stats.h"

// lists a friend with something to repair, with the slot of the first such item
void HammerneVisitUnit(void *COLLECTOR, void *TARGET) {
  s32 i;
  if (ForceGetRelation((((Unit802BB9C4 *)(((VisitorObj *)COLLECTOR)->unit))->GROUP), (((Unit802BB9C4 *)(TARGET))->GROUP)) != RELATION_HOSTILE) {
    for (i = 0; i < 4; i++) {
      if ((u8)ItemCanRepair(UnitGetItem(TARGET, i))) {
        KouhoListAdd(&lbl_802F99C0, (u8)(((Unit802BB9C4 *)(TARGET))->UX), (u8)(((Unit802BB9C4 *)(TARGET))->UY), (((Unit802BB9C4 *)(TARGET))->ID), (u8)i);
        return;
      }
    }
  }
}
