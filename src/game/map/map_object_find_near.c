#include "m2c/m2c_prelude.h"
#include "game/map/map_objects_list.h"

// the first object of a KIND on a tile or right beside it, 0 for any kind
EvEntry80335B58 *MapObjectFindNear(EvList80335B58 *LIST, s8 X, s8 Y, u8 KIND) {
  EvEntry80335B58 *ENTRY = LIST->entries;
  s32 i;
  for (i = 0; i < LIST->count; i++, ENTRY++) {
    s32 STEPS_X = X - ENTRY->x;
    s32 STEPS_Y = Y - ENTRY->y;
    if (STEPS_X * STEPS_X + STEPS_Y * STEPS_Y <= 1) {
      if (KIND == 0 || KIND == ENTRY->type) { return ENTRY; }
    }
  }
  return NULL;
}
