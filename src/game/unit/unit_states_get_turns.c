#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"

// the turns a state still lasts, 0 for the numbers without a state
s32 UnitStatesGetTurns(Unit802BB9C4Status *STATES, s32 STATE) {
  switch (STATE) {
  case STATE_POISON:
    return STATES->POISON;
  case STATE_CONFUSE:
    return 0;
  case STATE_SLEEP:
    return STATES->SLEEP;
  case STATE_SILENCE:
    return STATES->SILENCE;
  case STATE_SHOCK:
    return STATES->SHOCK;
  case STATE_PARALYSE:
    return STATES->PARALYSE;
  case 6:
    return 0;
  case 7:
    return 0;
  case 8:
    return 0;
  case 9:
    return 0;
  case 10:
    return 0;
  case 11:
    return 0;
  case 12:
    return 0;
  case 13:
    return 0;
  case STATE_MSHIELD:
    return STATES->MSHIELD;
  case STATE_TORCH:
    return STATES->TORCH;
  }
  return -1;
}
