#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"

// halves a support bonus. both partners' affinities were added, each counts for half
void SupportBonusHalve(Bonus8003BA74 *BONUS) {
    BONUS->ATTACK = BONUS->ATTACK >> 1;
    BONUS->DEFENSE = BONUS->DEFENSE >> 1;
    BONUS->HIT = BONUS->HIT >> 1;
    BONUS->AVOID = BONUS->AVOID >> 1;
    BONUS->CRITICAL = BONUS->CRITICAL >> 1;
    BONUS->CRITICAL_AVOID = BONUS->CRITICAL_AVOID >> 1;
}
