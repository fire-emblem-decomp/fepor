// the battle clear the setup entries (BattleSetUpUnitWithItem, BattleSetUpObject, BattleSetUpUnit, BattleSetUpSides) run before they fill a battle
#ifndef GAME_BATTLE_RESET_H
#define GAME_BATTLE_RESET_H

#include "game/battle/battle_record.h"
#include "game/proto/battle_side_clear.h"

PORT_C_BEGIN
void BattleLogClear(Battle8033AEACLog *LOG);
PORT_C_END

static inline void battle_reset(Battle8033AEAC *BATTLE) {
  BattleSideClear(&BATTLE->sides[0]);
  BattleSideClear(&BATTLE->sides[1]);
  BattleSideClear(&BATTLE->sides[2]);
  BattleLogClear(&BATTLE->log);
  BATTLE->dist = 0;
  BATTLE->flags = 0;
  BATTLE->name = NULL;
  BATTLE->nameLen = 0;
  BATTLE->TRIANGLE_PARTNERS[0] = 0;
  BATTLE->TRIANGLE_PARTNERS[1] = 0;
}

#endif
