#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#ifndef __MWERKS__
#include "game/unit/unit_record.h"
#endif

// experience after skills: doubled by paragon, seven tenths with blossom but at least 1, never more than a level
u8 UnitApplyExpSkills(sptr RECORD, u8 EXP) {
  s32 RESULT;

  if (EXP == 0) {
    return 0;
  }
  RESULT = EXP;
#ifdef __MWERKS__
  if (UnitTstSkill((void *)(RECORD + 0x1BC), SID_ELITE)) {
#else
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)RECORD;
  if (UnitTstSkill(UNIT->SKILLW, SID_ELITE)) {
#endif
    RESULT *= 2;
  }
#ifdef __MWERKS__
  if (UnitTstSkill((void *)(RECORD + 0x1BC), SID_FRAC90)) {
#else
  if (UnitTstSkill(UNIT->SKILLW, SID_FRAC90)) {
#endif
    RESULT = (RESULT * 7) / 10;
    if (RESULT < 1) {
      RESULT = 1;
    }
  }
  if (RESULT > 100) {
    RESULT = 100;
  }
  return RESULT;
}
