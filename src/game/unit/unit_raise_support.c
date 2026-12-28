#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"

#pragma opt_propagation off
#pragma opt_common_subs off
// gives a support one more point, unless it stands at a threshold and waits for its talk. it stops one point over the last
// one
void UnitRaiseSupport(Unit802BB9C4 *UNIT, s32 PARTNER) {
  if ((u8)UnitSupportTalkIsDue(UNIT, PARTNER) == 0) {
    Unit802BB9C4SupportTable *TABLE;
    Unit802BB9C4SupportEntry *ENTRY;
    u8 *POINTS;
    s32 OFFSET;
    POINTS = (u8 *)UNIT + PARTNER;
    POINTS[PORT_OFFSET(Unit802BB9C4, SUPPORT)]++;
    OFFSET = PARTNER * 8;
    TABLE = PORT_PTR(Unit802BB9C4SupportTable, UNIT->PERSON->SUPPORTS);
    ENTRY = (Unit802BB9C4SupportEntry *)((u8 *)TABLE + OFFSET + 8);
    if (POINTS[PORT_OFFSET(Unit802BB9C4, SUPPORT)] > (u8)(ENTRY->LV[2] + 1)) {
      POINTS[PORT_OFFSET(Unit802BB9C4, SUPPORT)] = ((Unit802BB9C4SupportEntry *)((u8 *)TABLE + OFFSET + 8))->LV[2] + 1;
    }
  }
}
