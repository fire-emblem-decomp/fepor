#include "m2c/m2c_prelude.h"
#include "game/map/rock_routes.h"
#include "game/map/map_objects_list.h"

// makes the list of the map's objects empty when the program starts
void MapObjectsInit(void) {
  EvList80335B58 *LIST = &MAP_OBJECTS;
  void **ROUTES = ROCK_ROUTES;
  u32 i;
  for (i = 0; i < 32; i++) {
    ROUTES[i] = 0;
  }
  LIST->count = 0;
  LIST->entries[0].x = 0;
  LIST->entries[0].y = 0;
  LIST->entries[0].type = MAP_EVENT_END;
  LIST->entries[0].arg = 0;
}

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const MapObjectsInit__ctor = (void *)MapObjectsInit;
