#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"

// the constructor of a battle
Battle8033AEAC *BattleConstruct(Battle8033AEAC *BATTLE) {
  BattleSideConstruct(&BATTLE->sides[0]);
  BattleSideConstruct(&BATTLE->sides[1]);
  BattleSideConstruct(&BATTLE->sides[2]);
  BATTLE->flags = 0;
  return BATTLE;
}
