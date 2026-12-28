#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/battle_functions_apart.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_stats.h"
#include "game/proto/battle_log.h"

s8 ClampChange(s32, s32, s32);

// changes the hp of the unit outside of a fight and logs it, for example by poison or a trap
void BattleChangeUserHP(Battle8033AEAC *BATTLE, s32 CHANGE) {
  Unit802BB9C4 *UNIT = &BATTLE->sides[0].unit;
  s32 HP = UNIT->UHP;

  CHANGE = ClampChange((s8)HP, UnitGetMaxHP(UNIT), (s8)CHANGE);
  UnitSetHP(UNIT, CHANGE + UNIT->HP);
  BattleLogAdd(&BATTLE->log, EV_ATTACKER_TURN, 0);
  BattleLogAdd(&BATTLE->log, EV_ATTACKER_HP_CHANGE, CHANGE);
  BattleLogAdd(&BATTLE->log, EV_HIT, 0);
  if (UNIT->HP <= 0) {
    BattleLogAdd(&BATTLE->log, EV_ATTACKER_DIED, 0);
  }
}
