#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"

// halt: a unit with this order stays where it is
s32 AiOrderHalt(void *UNIT) {
    return 1;
}
