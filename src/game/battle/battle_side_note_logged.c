#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/proto/unit_get_max_hp.h"
#pragma peephole off

// remembers the values the log holds, so only changes are logged next time
void BattleSideNoteLogged(Battle8033AEACSide *SIDE) {
  SIDE->SLOGGED_MAX_HP = UnitGetMaxHP(&SIDE->unit);
  SIDE->LOGGED_HP = SIDE->unit.UHP;
  SIDE->LOGGED_ATTACK = SIDE->attack;
  SIDE->LOGGED_DEFENSE = SIDE->defense;
  SIDE->LOGGED_HIT = SIDE->hit;
  SIDE->LOGGED_CRITICAL = SIDE->CRITICAL_RATE;
}
