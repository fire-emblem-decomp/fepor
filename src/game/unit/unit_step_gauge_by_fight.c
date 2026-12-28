#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_has_beast_accessory.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"

// moves the gauge of a laguz by a fight: 2 up in human form, 1 down in beast form. returns 1 when it is empty or full
u8 UnitStepGaugeByFight(Unit802BB9C4 *UNIT) {
  s32 CHANGE;

  if (!UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE)) {
    return 0;
  }
  if (UnitTstSkill(UNIT->SKILLS, SID_FIXEDBEAST)) {
    return 0;
  }
  if ((u8)UnitHasBeastAccessory(UNIT)) {
    return 0;
  }
  CHANGE = UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE) ? -1 : 2;
  UNIT->SGAUGE += CHANGE;
  if (UNIT->SGAUGE <= 0) {
    UNIT->SGAUGE = 0;
    return 1;
  }
  if (UNIT->SGAUGE >= TRANSFORM_FULL) {
    UNIT->SGAUGE = TRANSFORM_FULL;
    return 1;
  }
  return 0;
}
