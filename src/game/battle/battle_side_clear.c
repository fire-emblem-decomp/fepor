#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/battle_side_clear.h"

// empties a side. the values in the log are ones that no side has, so all of them are logged the first time
void BattleSideClear(Battle8033AEACSide *SIDE) {
  UnitClear(&SIDE->unit, 0);
  SIDE->original = NULL;
  ItemSlotClear(&SIDE->WEAPON);
  ItemSlotClear(&SIDE->HELD);
  SIDE->WEAPON_SLOT = -1;
  SIDE->STRIKE_RESULT = 0;
  SIDE->EFFECTIVE = 0;
  SIDE->attack = 0;
  SIDE->defense = 0;
  SIDE->speed = 0;
  SIDE->ACCURACY = 0;
  SIDE->AVOID = 0;
  SIDE->hit = 0;
  SIDE->CRITICAL = 0;
  SIDE->CRITICAL_AVOID = 0;
  SIDE->CRITICAL_RATE = 0;
  SIDE->DAMAGE = 0;
  SIDE->DRAIN = 0;
  SIDE->EFFECTIVE_AGAINST = 0;
  SIDE->TERRAIN = NULL;
  SIDE->TILE_DEFENSE = 0;
  SIDE->TILE_RESISTANCE = 0;
  SIDE->TILE_AVOID = 0;
  SIDE->TRIANGLE_POWER = 0;
  SIDE->TRIANGLE_HIT = 0;
  SIDE->RANK_UP = 0;
  SIDE->BROKE = 0;
  SIDE->USES_LEFT = 0;
  SIDE->EXP_GAINED = 0;
  SIDE->TRIANGLE_ATTACK = 0;
  SIDE->NO_COUNTER = 0;
  SIDE->REFLECT = 0;
  SIDE->DAMAGE_TOTAL = 0;
  SIDE->f2D0 = 0;
  SIDE->f2D4 = 0;
  SIDE->f2D5 = 0;
  SIDE->DID_DAMAGE = 0;
  SIDE->LV[STAT_RESISTANCE] = 0;
  SIDE->LV[STAT_DEFENSE] = 0;
  SIDE->LV[STAT_LUCK] = 0;
  SIDE->LV[STAT_SPEED] = 0;
  SIDE->LV[STAT_SKILL] = 0;
  SIDE->LV[STAT_MAGIC] = 0;
  SIDE->LV[STAT_STRENGTH] = 0;
  SIDE->LV[STAT_HP] = 0;
  SIDE->LOGGED_MAX_HP = 0xFF;
  SIDE->LOGGED_HP = 0xFF;
  SIDE->LOGGED_ATTACK = -1;
  SIDE->LOGGED_DEFENSE = -1;
  SIDE->LOGGED_HIT = -1;
  SIDE->LOGGED_CRITICAL = -1;
}
