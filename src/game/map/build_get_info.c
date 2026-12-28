#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/current_map.h"

// the kind of building a building on the map is
void *BuildGetInfo(void *BUILDING) {
    return ((Ent8037554C *)BUILDING)->INFO;
}
