#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/proto/battle_side_clear.h"

#ifdef __MWERKS__
void BattleLogClear(void *arg0);

// empties the battle record
void BattleClear(Battle8033AEAC *BATTLE) {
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
#else
void BattleClear(Battle8033AEAC *BATTLE) {
  for (int i = 0; i < 3; ++i) {
    BattleSideClear(&BATTLE->sides[i]);
  }
  BATTLE->STRIKER = 0;
  BATTLE->log.pos = 0;
  BATTLE->log.GROUP_FIRST = 0;
  BATTLE->log.events[0xFF].EVENT = 0;
  BATTLE->log.events[0xFF].pad1 = 0;
  BATTLE->log.events[0xFF].ARGUMENT = 0;
  BATTLE->log.events[0].EVENT = 0;
  BATTLE->log.events[0].ARGUMENT = 0;
  BATTLE->dist = 0;
  BATTLE->flags = 0;
  BATTLE->name = NULL;
  BATTLE->name2 = NULL;
  BATTLE->TRIANGLE_PARTNERS[0] = 0;
  BATTLE->TRIANGLE_PARTNERS[1] = 0;
}
#endif
