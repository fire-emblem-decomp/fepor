#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"

static inline s32 count_states(Unit802BB9C4Status *STATES) {
    s32 COUNT = 0;
    if (STATES->POISON) COUNT++;
    if (STATES->SLEEP) COUNT++;
    if (STATES->SILENCE) COUNT++;
    if (STATES->SHOCK) COUNT++;
    if (STATES->PARALYSE) COUNT++;
    return COUNT;
}

// 1 when counting down by a turn ends the last state of a unit
u8 UnitStatesEndThisTurn(Unit802BB9C4Status *STATES, u8 WHEN) {
    Unit802BB9C4Status NEXT;

    if (count_states(STATES) == 0) {
        return 0;
    }
    NEXT = *STATES;
    switch (WHEN) {
    case STATES_AT_START:
        if (NEXT.POISON) NEXT.POISON--;
        if (NEXT.SLEEP) NEXT.SLEEP--;
        if (NEXT.SILENCE) NEXT.SILENCE--;
        if (NEXT.SHOCK) NEXT.SHOCK--;
        if (NEXT.MSHIELD) NEXT.MSHIELD--;
        if (NEXT.TORCH) NEXT.TORCH--;
        break;
    case STATES_AT_END:
        if (NEXT.PARALYSE) NEXT.PARALYSE--;
        break;
    }
    if (count_states(&NEXT) == 0) {
        return 1;
    }
    return 0;
}
