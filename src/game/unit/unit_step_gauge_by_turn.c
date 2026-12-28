#include "m2c/m2c_prelude.h"
#include "game/proto/unit_has_beast_accessory.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"

// moves the gauge of a laguz by a turn: 4 up in human form, 3 down in beast form. returns 1 when it is empty or full
u8 UnitStepGaugeByTurn(Unit802BB9C4 *UNIT) {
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
  CHANGE = UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE) ? -3 : 4;
  UNIT->SGAUGE += CHANGE;
  if (UNIT->SGAUGE <= 0) {
    UNIT->GAUGE = 0;
    return 1;
  }
  if (UNIT->SGAUGE >= TRANSFORM_FULL) {
    UNIT->GAUGE = TRANSFORM_FULL;
    return 1;
  }
  return 0;
}
