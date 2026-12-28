#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"

// counts the states of a unit down by a turn
void UnitStatesCountDown(Unit802BB9C4Status *STATES, u8 WHEN) {
  switch (WHEN) {
  case STATES_AT_START:
    if (STATES->POISON) STATES->POISON--;
    if (STATES->SLEEP) STATES->SLEEP--;
    if (STATES->SILENCE) STATES->SILENCE--;
    if (STATES->SHOCK) STATES->SHOCK--;
    if (STATES->MSHIELD) STATES->MSHIELD--;
    if (STATES->TORCH) STATES->TORCH--;
    break;
  case STATES_AT_END:
    if (STATES->PARALYSE) STATES->PARALYSE--;
    break;
  }
}
