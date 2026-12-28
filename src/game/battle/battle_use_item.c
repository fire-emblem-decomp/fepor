#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/unit/unit_record.h"
#include "game/battle/battle_record.h"
#include "game/proto/battle_functions_apart.h"

// uses an item that changes no hp: one use goes and the log gets a plain hit
void BattleUseItem(char *BATTLE_DATA, s32 SLOT) {
    Battle8033AEAC *BATTLE = (Battle8033AEAC *)BATTLE_DATA;
    BATTLE->flags |= BATTLE_ITEM;
    BattleSideTakeItem(&BATTLE->sides[0], SLOT);
    BattleUpdateValues(BATTLE, &BATTLE->sides[0], &BATTLE->sides[1], 0);
    BattleLogAdd(&BATTLE->log, EV_VALUES_SET, 0);
    BattleSidePrint(&BATTLE->sides[0]);
    BattleLogAdd(&BATTLE->log, EV_ATTACKER_TURN, 0);
    BattleLogAdd(&BATTLE->log, EV_HIT, 0);
    BattleLogAdd(&BATTLE->log, EV_ATTACKER_WON, 0);
    BattleSideWearWeapon(&BATTLE->sides[0]);
}
