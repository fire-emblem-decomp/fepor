#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/battle/battle_record.h"
#include "game/proto/battle_functions_apart.h"

#pragma opt_common_subs off
// the battle values for a forecast, without any strike
void BattleForecast(Battle8033AEAC *BATTLE, void *COMMAND) {
  BattleUpdateValues(BATTLE, &BATTLE->sides[0], &BATTLE->sides[1], 0);
#ifdef __MWERKS__
  (*(void (*)(void *, void *, s32))&BattleStartSkills)(BATTLE, COMMAND, 1);
#else
  BattleStartSkills(BATTLE, (u8)(uptr)COMMAND, 1);
#endif
  BATTLE->STRIKER = 0;
  BattleUpdateValues(BATTLE, &BATTLE->sides[0], &BATTLE->sides[1], 0);
  BattleLogAdd(&BATTLE->log, EV_VALUES_SET, 0);
}
