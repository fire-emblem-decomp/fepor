#include "m2c/m2c_prelude.h"
#include "game/map/map_objects_list.h"
#include "game/proto/map_functions.h"
#include "game/map/rock_routes.h"

// the way a rock rolls, as AiMarkPath takes it
sptr MapObjectGetRockRoute(void *EVENT) {
  return (sptr)ROCK_ROUTES[((const EvEntry80335B58 *)EVENT)->ROUTE];
}
