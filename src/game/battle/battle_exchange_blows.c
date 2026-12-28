#include "m2c/m2c_prelude.h"
#include "game/battle/battle_record.h"
#include "game/map/game_state.h"
#include "game/proto/battle_functions_apart.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/battle_functions.h"

static inline u8 is_over(Battle8033AEAC *BATTLE) {
  if (BATTLE->sides[0].unit.HP == 0) return 1;
  if (BATTLE->sides[1].unit.HP == 0) return 1;
  return 0;
}

static inline u8 defender_turn(Battle8033AEAC *BATTLE) {
  BATTLE->STRIKER = 1;
  BattleLogAdd(&BATTLE->log, EV_DEFENDER_TURN, 0);
  BattleTakeTurn(BATTLE, &BATTLE->sides[1], &BATTLE->sides[0]);
  return is_over(BATTLE);
}

static inline u8 attacker_turn(Battle8033AEAC *BATTLE) {
  BATTLE->STRIKER = 0;
  BattleLogAdd(&BATTLE->log, EV_ATTACKER_TURN, 0);
  BattleTakeTurn(BATTLE, &BATTLE->sides[0], &BATTLE->sides[1]);
  return is_over(BATTLE);
}

// the exchange of blows. the attacker goes first unless the defender has vantage, then the other side answers, and a side
// with 4 more attack speed strikes a second time. guard stops the answer. whoever wins gets the win counted
void BattleExchangeBlows(Battle8033AEAC *BATTLE) {
  if (BATTLE->sides[1].unit.HP == 0) {
    BattleLogAdd(&BATTLE->log, EV_DEFENDER_DIED, 0);
    return;
  }
  // first exchange
  if (UnitTstSkill(BATTLE->sides[1].unit.SKILLS, SID_AMBUSH)) {
    if (defender_turn(BATTLE)) goto end;
    if (BATTLE->sides[1].NO_COUNTER == 0) {
      if (attacker_turn(BATTLE)) goto end;
    }
  } else {
    if (attacker_turn(BATTLE)) goto end;
    if (BATTLE->sides[0].NO_COUNTER == 0) {
      if (defender_turn(BATTLE)) goto end;
    }
  }
  if (BATTLE->sides[0].speed >= BATTLE->sides[1].speed + FOLLOW_UP_SPEED && !(BATTLE->flags & BATTLE_SHOOTER) && BATTLE->sides[1].NO_COUNTER == 0) {
    BATTLE->STRIKER = 0;
    BattleLogAdd(&BATTLE->log, EV_ATTACKER_TURN, 0);
    BattleLogAdd(&BATTLE->log, EV_FOLLOW_UP, 0);
    BattleTakeTurn(BATTLE, &BATTLE->sides[0], &BATTLE->sides[1]);
    if (is_over(BATTLE)) goto end;
  }
  if (BATTLE->sides[1].speed >= BATTLE->sides[0].speed + FOLLOW_UP_SPEED && BATTLE->sides[0].NO_COUNTER == 0) {
    BATTLE->STRIKER = 1;
    BattleLogAdd(&BATTLE->log, EV_DEFENDER_TURN, 0);
    BattleLogAdd(&BATTLE->log, EV_FOLLOW_UP, 0);
    BattleTakeTurn(BATTLE, &BATTLE->sides[1], &BATTLE->sides[0]);
  }
end:
  if (BATTLE->sides[0].unit.HP == 0) {
    BattleLogAdd(&BATTLE->log, EV_ATTACKER_DIED, 0);
    ((Unit802BB9C4 *)BATTLE->sides[1].original)->F228.UCHAPTER_KILLS++;
    ((Unit802BB9C4 *)BATTLE->sides[1].original)->F228.KILLS++;
    ((Unit802BB9C4 *)BATTLE->sides[1].original)->F228.LAST_CHAPTER = lbl_8033A708.CHAPTER;
  } else if (BATTLE->sides[1].unit.HP == 0) {
    BattleLogAdd(&BATTLE->log, EV_DEFENDER_DIED, 0);
    ((Unit802BB9C4 *)BATTLE->sides[0].original)->F228.UCHAPTER_KILLS++;
    ((Unit802BB9C4 *)BATTLE->sides[0].original)->F228.KILLS++;
    ((Unit802BB9C4 *)BATTLE->sides[0].original)->F228.LAST_CHAPTER = lbl_8033A708.CHAPTER;
  }
}
