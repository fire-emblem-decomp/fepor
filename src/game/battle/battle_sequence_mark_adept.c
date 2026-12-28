#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/battle/battle_sequence.h"

// marks the next strikes as adept's: twice the number the attacker has
void BattleSequenceMarkAdept(Seq802FA298 *SEQUENCE, s32 STRIKES) {
  s32 i;
  for (i = 0; i < STRIKES * 2; i++) {
    SEQUENCE->flags[SEQUENCE->pos + i] |= STRIKE_CONTINUATION;
  }
}
