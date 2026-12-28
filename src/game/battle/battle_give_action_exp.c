#include "m2c/m2c_prelude.h"
#include "game/proto/battle_exp.h"
#include "game/unit/unit_record.h"
#include "game/battle/battle_record.h"
#include "game/proto/battle_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_stats.h"
#include "game/proto/battle_log.h"

// gives the user of an item or a command experience and logs it
void BattleGiveActionExp(Battle8033AEAC *BATTLE, u8 EXP) {
  Unit802BB9C4 *UNIT = &BATTLE->sides[0].unit;
  u8 GAINED = UnitApplyExpSkills((sptr)UNIT, EXP);
  if (GAINED > UnitGetExpRoom(UNIT)) {
    GAINED = UnitGetExpRoom(UNIT);
  }
  if (GAINED != 0) {
    BattleLogAdd(&BATTLE->log, EV_ATTACKER_WON, 0);
    BattleLogAdd(&BATTLE->log, EV_EXP_BEFORE, UnitGetExp(UNIT));
    BattleLogAdd(&BATTLE->log, EV_EXP_GAINED, GAINED);
    BattleGainExp(&BATTLE->sides[0], GAINED, 0, &BATTLE->log);
  }
}
