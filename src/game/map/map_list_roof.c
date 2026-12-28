#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/map/current_map.h"

// lists the parts of the roof that ROOF is a part of, and returns how many there are
s32 MapListRoof(void *MAP, void *ROOF, void *LIST) {
  return MapAddRoofParts((Obj8037554C *)MAP, (Ent8037554C *)ROOF, (Ent8037554C **)LIST, 0);
}
