#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
// adds to the eight stat gains of a unit and cuts them back to the class limits
void UnitAddStats(void *RECORD, void *STATS) {
    Unit802BB9C4 *UNIT = RECORD;
    const u8 *GAINS = STATS;
    UNIT->GAINS[STAT_HP] += *GAINS++;
    UNIT->GAINS[STAT_STRENGTH] += *GAINS++;
    UNIT->GAINS[STAT_MAGIC] += *GAINS++;
    UNIT->GAINS[STAT_SKILL] += *GAINS++;
    UNIT->GAINS[STAT_SPEED] += *GAINS++;
    UNIT->GAINS[STAT_LUCK] += *GAINS++;
    UNIT->GAINS[STAT_DEFENSE] += *GAINS++;
    UNIT->GAINS[STAT_RESISTANCE] += *GAINS;
    UnitLimitStats(RECORD);
}
