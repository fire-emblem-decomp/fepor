#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/map_objects_list.h"
#include "game/map/rock_routes.h"

// takes all objects off the map and forgets the routes of the rocks
void MapObjectsClear(EvList80335B58 *LIST) {
  u32 i;
  LIST->count = 0;
  LIST->entries[0].x = 0;
  LIST->entries[0].y = 0;
  LIST->entries[0].type = MAP_EVENT_END;
  LIST->entries[0].arg = 0;
  for (i = 0; i < 32; i++) {
    ROCK_ROUTES[i] = 0;
  }
}
