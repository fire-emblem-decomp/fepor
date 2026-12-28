#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"

// puts a unit into a state for a number of turns
void UnitStatesSetTurns(Unit802BB9C4Status *STATES, s32 STATE, s32 TURNS) {
  switch (STATE) {
  case STATE_POISON:
    STATES->POISON = TURNS;
    break;
  case STATE_SLEEP:
    STATES->SLEEP = TURNS;
    break;
  case STATE_SILENCE:
    STATES->SILENCE = TURNS;
    break;
  case STATE_SHOCK:
    STATES->SHOCK = TURNS;
    break;
  case STATE_PARALYSE:
    STATES->PARALYSE = TURNS;
    break;
  case STATE_MSHIELD:
    STATES->MSHIELD = TURNS;
    break;
  case STATE_TORCH:
    STATES->TORCH = TURNS;
    break;
  }
}
