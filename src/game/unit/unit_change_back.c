#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"

// a laguz takes its human form again with an empty gauge. lycanthrope keeps it full, it never changes back
void UnitChangeBack(Unit802BB9C4 *UNIT) {
  if (UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE) != 0) {
    UNIT->GAUGE = TRANSFORM_FULL;
  } else {
    UNIT->GAUGE = 0;
  }
  UnitNoteBeastAccessory(UNIT);
}
