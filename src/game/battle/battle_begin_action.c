#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/battle/battle_record.h"
#include "game/proto/battle_functions_apart.h"

// starts the log of an action that is no fight, for the unit that is set up
void BattleBeginAction(Battle8033AEAC *BATTLE) {
  BATTLE->flags |= BATTLE_NO_FIGHT;
  BattleUpdateValues(BATTLE, &BATTLE->sides[0], &BATTLE->sides[1], 0);
  BattleLogAdd(&BATTLE->log, EV_VALUES_SET, 0);
}
