#include "m2c/m2c_prelude.h"
#include "game/proto/map_object_add.h"

#include "game/map/map_objects_list.h"

// puts an object on a tile, at the end of the list
char *MapObjectAdd(char *LIST_BYTES, s8 X, s8 Y, u8 KIND, u8 ARGUMENT) {
  EvList80335B58 *LIST = (EvList80335B58 *)LIST_BYTES;
  char *PLACE = LIST_BYTES + LIST->count * sizeof(EvEntry80335B58);
  EvEntry80335B58 *ENTRY = (EvEntry80335B58 *)PLACE;

  ENTRY->x = X;
  ENTRY->y = Y;
  ENTRY->type = KIND;
  ENTRY->arg = ARGUMENT;
  (ENTRY + 1)->type = MAP_EVENT_END;
  LIST->count++;
  return PLACE;
}
