#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions_apart.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/battle_functions.h"
#include "game/unit/unit_record.h"
#include "game/battle/battle_record.h"
#include "game/proto/unit_stats.h"

#include "game/proto/map_functions.h"

// uses an item that heals its user
void BattleUseHealingItem(Battle8033AEAC *BATTLE, s32 SLOT, s8 HEAL) {
  Battle8033AEACSide *SIDE = &BATTLE->sides[0];
  s8 HP;

  BATTLE->flagsS |= BATTLE_ITEM;
  BattleSideTakeItem(SIDE, SLOT);
  BattleUpdateValues(BATTLE, SIDE, &BATTLE->sides[1], 0);
  BattleLogAdd(&BATTLE->log, EV_VALUES_SET, 0);
  BattleSidePrint(SIDE);
  HP = SIDE->unit.HP;
  HEAL = (s8)ClampChange(HP, UnitGetMaxHP(&SIDE->unit), HEAL);
  UnitSetHP(&SIDE->unit, HEAL + SIDE->unit.HP);
  BattleLogAdd(&BATTLE->log, EV_ATTACKER_TURN, 0);
  BattleLogAdd(&BATTLE->log, EV_ATTACKER_HP_CHANGE, HEAL);
  BattleLogAdd(&BATTLE->log, EV_HIT, 0);
  BattleLogAdd(&BATTLE->log, EV_ATTACKER_WON, 0);
  BattleSideWearWeapon(SIDE);
}
