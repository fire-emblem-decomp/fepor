#include "m2c/m2c_prelude.h"
#include "game/battle/battle_record.h"
#include "game/proto/item.h"
#include "game/proto/battle_functions.h"

static inline s32 strike_count(Battle8033AEAC *BATTLE, Battle8033AEACSide *SIDE, Battle8033AEACSide *OTHER) {
  s32 COUNT;

  if (BattleSideGetWeapon(SIDE)->ITEM == NULL) {
    return 0;
  }
  if (SIDE->unit.ST.SLEEP || SIDE->unit.ST.PARALYSE) {
    return 0;
  }
  COUNT = 1;
  if (*ItemGetFlags(BattleSideGetWeapon(SIDE)) & ITEM_TWICE) {
    COUNT <<= 1;
  }
  if (!(BATTLE->flags & BATTLE_SHOOTER) && SIDE->speed >= OTHER->speed + FOLLOW_UP_SPEED) {
    COUNT <<= 1;
  }
  return COUNT;
}

// how many times a side strikes in a fight, for the forecast: twice with a brave weapon and twice that again with 4 more
// attack speed. a side without a weapon, asleep or paralysed doesn't strike
s32 BattleGetStrikeCount(Battle8033AEAC *BATTLE, s32 SIDE) {
  if (SIDE == 0) {
    return strike_count(BATTLE, &BATTLE->sides[0], &BATTLE->sides[1]);
  }
  return strike_count(BATTLE, &BATTLE->sides[1], &BATTLE->sides[0]);
}
