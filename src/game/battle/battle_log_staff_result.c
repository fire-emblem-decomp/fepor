#include "m2c/m2c_prelude.h"
#include "game/battle/battle_record.h"
#include "game/proto/battle_functions_apart.h"

// logs whether a staff with a hit rate worked
void BattleLogStaffResult(Battle8033AEAC *BATTLE, u8 WORKED) {
  BattleLogAdd(&BATTLE->log, EV_ATTACKER_TURN, 0);
  BattleLogAdd(&BATTLE->log, (u8)(WORKED ? 0x50 : 0x52), 0);
}
