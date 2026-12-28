#include "m2c/m2c_prelude.h"
#include "game/battle/battle_setup.h"

// sets up a fight of two sides
void BattleSetUpSides(Battle8033AEAC *BATTLE, const Tgt801A9EB0 *ATTACKER, const Tgt801A9EB0 *DEFENDER) {
  battle_setup(BATTLE, ATTACKER, DEFENDER);
}
