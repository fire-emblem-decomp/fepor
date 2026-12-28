#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/ident_base.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_row_record.h"

// sets the behaviour that attacks with the unit and starts it at its first step
void UnitSetCpAttackSeq(void *RECORD, sptr KEY) {
  const AiEnt80375BA0 *ROW = IdentFind((const char *)KEY);
  if (ROW != NULL) {
    Unit802BB9C4 *UNIT = RECORD;
    UNIT->ATTACK_BEHAVIOUR = PORT_BPTR(void, ROW->x14.ptr);
    UNIT->ATTACK_STEP = 0;
  }
}
