#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_row_record.h"
#include "game/proto/unit_functions.h"
#include "game/proto/ident_base.h"

// sets how a unit of the computer heals itself, by the name of the behaviour
void UnitSetCpHealSeq(void *UNIT, sptr KEY) {
  AiName80375BA0 *BEHAVIOUR;

  BEHAVIOUR = IdentFind((const char *)KEY);
  if (BEHAVIOUR != NULL) {
    ((Unit802BB9C4 *)UNIT)->HEAL_BEHAVIOUR = PORT_BPTR(char, *BEHAVIOUR);
  }
}
