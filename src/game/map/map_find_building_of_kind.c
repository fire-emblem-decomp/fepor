#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/current_map.h"

// the building on the map that is of a kind
Ent8037554C *MapFindBuildingOfKind(Obj8037554C *MAP, uptr KIND) {
  s32 i;

  if (KIND == 0) {
    return NULL;
  }
  for (i = MAP->COUNT - 1; i >= 0; i--) {
    if ((uptr)MAP->BUILDINGS[i].INFO == KIND) {
      return &MAP->BUILDINGS[i];
    }
  }
  return NULL;
}
