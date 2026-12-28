#include "m2c/m2c_prelude.h"
#include "game/proto/map_object_find.h"
#include "game/map/map_objects_list.h"

// the object on a tile, 0 as TYPE takes any kind
EvEntry80335B58 *MapObjectFind(void *LIST, s8 X, s8 Y, u8 TYPE) {
  s32 i;
  EvEntry80335B58 *EVENT = LIST;

  for (i = 0; i < ((EvList80335B58 *)LIST)->count; i++, EVENT++) {
    if (X == EVENT->x && Y == EVENT->y) {
      if (TYPE == 0 || TYPE == EVENT->type) {
        return EVENT;
      }
    }
  }
  return NULL;
}
