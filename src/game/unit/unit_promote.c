#include "m2c/m2c_prelude.h"
#include "game/proto/ident_base.h"
#include "game/proto/unit_stats.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_tst_skill.h"
#pragma cplusplus on
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/unit/unit_record.h"

static inline u8 half_of(u8 V) {
  s32 VALUE = (s32)(u64)V;
  return VALUE / 2;
}

struct StatPair {
  u8 *LIMIT;
  u8 *CURRENT;
  StatPair(Unit802BB9C4 *OWNER, u8 INDEX) {
    LIMIT = (u8 *)OWNER->CLASS;
    LIMIT += INDEX;
    CURRENT = (u8 *)OWNER + INDEX;
  }
  void raise() {
    if (CURRENT[UNIT802BB9C4_OFF(RANK)] < LIMIT[UNIT802BB9C4_REC_OFF(Unit802BB9C4Class, RANK)]) {
      CURRENT[UNIT802BB9C4_OFF(RANK)] = LIMIT[UNIT802BB9C4_REC_OFF(Unit802BB9C4Class, RANK)];
    }
  }
};

#pragma push
#pragma opt_propagation off
// promotes the unit: its class and the class skills change, smite replaces shove, weapon ranks rise to what the new class
// starts with, level 1 without experience, the growth counters are halved and the unit is healed
extern "C" void UnitPromote(Unit802BB9C4 *UNIT) {
  u8 i;
  s32 j;
  Unit802BB9C4Class *CLASS;

  CLASS = UNIT->CLASS;
  UNIT->SKILLW[0] &= ~CLASS->SKILLW[0];
  UNIT->SKILLW[1] &= ~CLASS->SKILLW[1];
  UNIT->SKILLW[2] &= ~CLASS->SKILLW[2];
  UNIT->SKILLW[3] &= ~CLASS->SKILLW[3];
  UNIT->CLASS = PORT_PTR(char, UNIT->CLASS->COUNTERPART) ? (Unit802BB9C4Class *)IdentFind(PORT_PTR(char, UNIT->CLASS->COUNTERPART)) : 0;
  CLASS = UNIT->CLASS;
  UNIT->SKILLW[0] |= CLASS->SKILLW[0];
  UNIT->SKILLW[1] |= CLASS->SKILLW[1];
  UNIT->SKILLW[2] |= CLASS->SKILLW[2];
  UNIT->SKILLW[3] |= CLASS->SKILLW[3];
  if (!(u8)UnitTstSkill(UNIT->SKILLW, SID_TACKLE)) {
    UnitClrSkill(UNIT->SKILLW, SID_TACKLE2);
  }
  for (j = 0; j < 8; j++) {
    i = j;
    StatPair PAIR(UNIT, i);
    PAIR.raise();
  }
  UNIT->LEVEL = 1;
  UnitSetEXP(UNIT, 0);
  for (j = 0; j < 8; j++) {
    UNIT->GROW[j] = half_of(UNIT->GROW[j]);
  }
  UNIT->FLAGS &= ~UNIT_CLASS_CHANGE_DUE;
  UnitSetHP(UNIT, UnitGetMaxHP(UNIT));
}
#pragma pop
