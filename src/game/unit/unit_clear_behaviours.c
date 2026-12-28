#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"

// clears the unit's behaviours, so it stands and does nothing
void UnitClearBehaviours(void *RECORD) {
    Unit802BB9C4 *UNIT = RECORD;
    UNIT->ATTACK_BEHAVIOUR = NULL;
    UNIT->MOVE_BEHAVIOUR = NULL;
    UNIT->HEAL_BEHAVIOUR = NULL;
    UNIT->AI = NULL;
    UNIT->TURN_GROUP = 0;
    UNIT->TURN_ORDER = 0;
    UNIT->ATTACK_STEP = 0;
    UNIT->MOVE_STEP = 0;
    UNIT->FLAGS2 = 0;
    UNIT->TIMES_DONE = 0;
    UNIT->ROUTE_POINT = 0;
    UNIT->W25C = 0;
    UNIT->ROUTE = 0x10;
}
