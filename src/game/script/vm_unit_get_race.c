#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/unit/unit_record.h"

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID != 0) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

// script call UnitGetRace: 0 beorc, 1 a laguz in human form, 2 a laguz in beast form
s32 vm_UnitGetRace(u8 UNIT_ID) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);

  if (UNIT == NULL || UNIT->PERSON == 0) {
    return 0;
  }
  if (UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE) != 0) {
    return 2;
  }
  return UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE) != 0;
}
