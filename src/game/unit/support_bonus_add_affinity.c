#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/unit/support_bonus.h"
#include "game/system/database_tables.h"
#include "game/proto/unit_functions.h"
#include "game/proto/system_functions.h"

// adds what a unit's affinity gives at a support level: the level times each of the six values of its row in DivineData
void SupportBonusAddAffinity(void *RECORD, u8 LEVEL, Bonus8003BA74 *BONUS) {
    Tbl803754AC *AFFINITY;

    AFFINITY = AffinityGet(((Unit802BB9C4 *)RECORD)->PERSON->AFFINITY);
    BONUS->ATTACK = (s8) (BONUS->ATTACK + (LEVEL * AFFINITY->BONUS[0]));
    BONUS->DEFENSE = (s8) (BONUS->DEFENSE + (LEVEL * AFFINITY->BONUS[1]));
    BONUS->HIT = (s8) (BONUS->HIT + (LEVEL * AFFINITY->BONUS[2]));
    BONUS->AVOID = (s8) (BONUS->AVOID + (LEVEL * AFFINITY->BONUS[3]));
    BONUS->CRITICAL = (s8) (BONUS->CRITICAL + (LEVEL * AFFINITY->BONUS[4]));
    BONUS->CRITICAL_AVOID = (s8) (BONUS->CRITICAL_AVOID + (LEVEL * AFFINITY->BONUS[5]));
}
