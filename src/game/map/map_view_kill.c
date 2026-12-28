#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_cursor.h"

void MapViewKill(void) {
  MapCursorDelete();
  MapMarkersEnd();
}
