#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"

void CpPerformOpen(void *SELF);

// plays the action the unit has decided on
void CpDecidePerform(void *SELF) {
    CpPerformOpen(SELF);
}
