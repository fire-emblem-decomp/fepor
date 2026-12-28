#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/proto/system_functions.h"
#include "game/battle/battle_record.h"
#include "game/battle/battle_sequence.h"

// rolls one strike: what a script asks for, a sure critical hit for a triangle attack, else hit and then critical.
// RollAverage takes the mean of two numbers, so good rates are better than they look and bad ones worse
s32 BattleSideRollStrike(u8 *SIDE_DATA) {
  Battle8033AEACSide *SIDE = (Battle8033AEACSide *)SIDE_DATA;
  Seq802FA298 *SEQUENCE = &lbl_802FA298;
  u8 FORCED = SEQUENCE->bytes[SEQUENCE->pos];

  if (FORCED & FORCE_HIT) return EV_HIT;
  if (FORCED & FORCE_CRITICAL) return EV_CRITICAL;
  if (FORCED & FORCE_MISS) return EV_MISS;
  if (SIDE->TRIANGLE_ATTACK) {
    SIDE->TRIANGLE_ATTACK = 0;
    lbl_8033AEAC.flags |= BATTLE_TRIANGLE;
    return EV_CRITICAL;
  }
  if (!RollAverage(SIDE->hit)) return EV_MISS;
  return RollPercent(SIDE->CRITICAL_RATE) ? (s32)EV_CRITICAL : (s32)EV_HIT;
}
