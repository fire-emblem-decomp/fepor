#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/battle/battle_sequence.h"

// marks two strikes as aether's: the first one drains like sol, the second one halves the defense like luna
void BattleSequenceMarkAether(Seq802FA298 *SEQUENCE, s32 STRIKE) {
  SEQUENCE->flags[SEQUENCE->pos + STRIKE] |= STRIKE_SUNMOON | STRIKE_SUNTRICK;
  SEQUENCE->flags[SEQUENCE->pos + STRIKE + 1] |= STRIKE_MOONTRICK;
}
