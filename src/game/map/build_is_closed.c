#include "m2c/m2c_prelude.h"
#include "game/map/current_map.h"
#include "game/proto/map_functions.h"

// whether a door or roof is closed
s32 BuildIsClosed(void *BUILDING) {
    return (((const Ent8037554C *)BUILDING)->FLAGS & (BUILDING_IS_HIDDEN | BUILDING_IS_OPEN)) == 0;
}
