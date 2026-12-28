#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/battle/battle_sequence.h"

// marks five strikes from the given one on as astra's
void BattleSequenceMarkAstra(Seq802FA298 *SEQUENCE, s32 STRIKE) {
  s32 i;
  for (i = 0; i < 5; i++) {
    SEQUENCE->flags[SEQUENCE->pos + STRIKE + i] |= STRIKE_STARTRICK;
  }
}
