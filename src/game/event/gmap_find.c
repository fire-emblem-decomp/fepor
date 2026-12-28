#include "m2c/m2c_prelude.h"
#include "game/event/gmap_record.h"
#include "game/proto/event_functions.h"

#ifdef PORT_GAME_SDK
int strcmp(const char *, const char *);
#endif

// the open world map with this name (RID_GMAP_...), NULL for none
GMap *GMapFind(char *NAME) {
  s32 i;

  for (i = 0; i < GMAPS; i++) {
    if ((GMAP_SLOTS[i].FLAGS & GMAP_USED) && strcmp(GMAP_SLOTS[i].DEFINITION->NAME, NAME) == 0) {
      return &GMAP_SLOTS[i];
    }
  }
  return NULL;
}
