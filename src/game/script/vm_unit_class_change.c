#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/event_runner.h"
#include "game/proto/class_change.h"
#include "game/unit/unit_record.h"

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return NULL;
}

// script call UnitClassChange
s32 vm_UnitClassChange(u8 UNIT_ID) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);
  if (UNIT == NULL || UNIT->PERSON == NULL) return 0;
  if (!UnitTstSkill(UNIT->SKILLS, SID_EVENTCC)) return 0;
  ClassChangeOpen(UNIT, EventGetParent());
  VmYield();
  return 1;
}
