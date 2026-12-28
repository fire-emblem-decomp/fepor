#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions_apart.h"

// base luck: person and gains, no class limits it
s8 UnitGetBaseLuck(Unit802BB9C4 *UNIT) {
    s8 STAT;

    STAT = UNIT->PERSON->BASES[STAT_LUCK] + UNIT->GAINS[STAT_LUCK];
    if (STAT > LUCK_CAP) {
        STAT = LUCK_CAP;
    }
    if (STAT < 0) {
        return 0;
    }
    return STAT;
}
