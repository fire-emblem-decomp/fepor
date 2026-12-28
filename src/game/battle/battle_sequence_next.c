#include "m2c/m2c_prelude.h"
#include "game/battle/battle_sequence.h"
#include "game/proto/battle_functions.h"

// goes on to the next blow of a battle whose course is set
void BattleSequenceNext(void *SEQUENCE_DATA) {
  Seq802FA298 *SEQUENCE = (Seq802FA298 *)SEQUENCE_DATA;
  SEQUENCE->pos++;
}
