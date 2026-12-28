#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/item/item_record.h"
#include "game/battle/battle_record.h"
#include "game/proto/battle_functions_apart.h"

// uses the staff in a slot: rank experience and one use
void BattleUseStaff(Battle8033AEAC *BATTLE, s32 SLOT) {
  Battle8033AEACSide *SIDE = &BATTLE->sides[0];
  BATTLE->flags |= BATTLE_NO_FIGHT;
  BattleSideTakeItem(SIDE, SLOT);
  BattleUpdateValues(BATTLE, SIDE, &BATTLE->sides[1], 0);
  BattleLogAdd(&BATTLE->log, EV_VALUES_SET, 0);
  BattleSideGainRankExp(SIDE, BattleSideGetWeapon(SIDE));
  BattleSideWearWeapon(SIDE);
}
