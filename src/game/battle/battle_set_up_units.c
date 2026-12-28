#include "m2c/m2c_prelude.h"
#include "game/battle/battle_setup.h"
#include "game/battle/battle_unit_targets.h"

// sets up a fight of two units on their tiles with their equipped weapons
void BattleSetUpUnits(Battle8033AEAC *BATTLE, Unit802BB9C4 *ATTACKER, Unit802BB9C4 *DEFENDER) {
  Tgt801A9EB0 ATTACK;
  Tgt801A9EB0 DEFEND;

  DEFEND = lbl_80285210;
  DEFEND.UNIT = DEFENDER;
  DEFEND.X = DEFENDER->UX;
  DEFEND.Y = DEFENDER->UY;
  ATTACK = lbl_80285200;
  ATTACK.UNIT = ATTACKER;
  ATTACK.X = ATTACKER->UX;
  ATTACK.Y = ATTACKER->UY;
  battle_setup(BATTLE, &ATTACK, &DEFEND);
}
