#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ident_base.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_wounds.h"

// 1 when a unit sees to its own wounds: always under orders, otherwise as its healing behaviour says
u8 AiSeeksHealing(void *UNIT) {
    if (AiFollowsOrders(UNIT) != 0) {
        return 1;
    }
    return ((const Ai8010CD0C *)IdentFind(((Unit802BB9C4 *)UNIT)->HEAL_BEHAVIOUR))->SEEKS_HEALING != 0;
}
