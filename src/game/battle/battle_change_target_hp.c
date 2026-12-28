#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions_apart.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/map_functions.h"
#include "game/proto/unit_stats.h"
#include "game/proto/battle_log.h"

// changes the hp of the other unit outside of a fight and logs it, a healing staff for example
void BattleChangeTargetHP(Battle8033AEAC *BATTLE, s8 CHANGE) {
  u8 HP = BATTLE->sides[1].unit.UHP;
  CHANGE = ClampChange((s8)HP, UnitGetMaxHP(&BATTLE->sides[1].unit), CHANGE);
  UnitSetHP(&BATTLE->sides[1].unit, CHANGE + BATTLE->sides[1].unit.HP);
  BattleLogAdd(&BATTLE->log, EV_ATTACKER_TURN, 0);
  BattleLogAdd(&BATTLE->log, EV_DEFENDER_HP_CHANGE, CHANGE);
  BattleLogAdd(&BATTLE->log, EV_HIT, 0);
}
