#include "m2c/m2c_prelude.h"
#include "game/map/map_objects_list.h"
#include "game/proto/map_functions.h"

// puts a rock on the map, by the tile it is pushed from
void MapObjectAddRock(EvList80335B58 *LIST, s8 X, s8 Y, u8 DIRECTION, s32 ROUTE) {
  EvEntry80335B58 *ENTRY = &LIST->entries[LIST->count];

  ENTRY->x = X;
  ENTRY->y = Y;
  ENTRY->type = MAP_EVENT_ROCK;
  ENTRY->arg = DIRECTION;
  ENTRY[1].type = 0;
  LIST->count++;
  ENTRY->HP = 0;
  ENTRY->MAX_HP = 0;
  ENTRY->f6 = 0;
  ENTRY->ROUTE = ROUTE;
}
