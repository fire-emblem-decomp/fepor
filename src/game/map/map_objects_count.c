#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/map_objects_list.h"

// how many objects the map has
s32 MapObjectsCount(void *LIST) {
  return ((EvList80335B58 *)LIST)->count;
}
