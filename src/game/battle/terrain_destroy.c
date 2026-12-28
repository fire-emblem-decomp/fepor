#include "m2c/m2c_prelude.h"
#include "game/window_and_item_vtbl.h"
#include "game/game_new.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/map_unload.h"

#ifdef __MWERKS__
void __dl__FPv(void *);

#include "game/battle/battle_terrain_record.h"
// destroys the terrain of a battle, the map goes with it
void *TerrainDestroy(void *OBJECT, s16 DELETES) {
  if (OBJECT != NULL) {
    ((Terrain80167050 *)OBJECT)->BASE.VT = VTABLE_ADDRESS_8028E1BC(lbl_8029DDD0);
    MapUnload(MapGetCurrent());
    WidgetDestroy(OBJECT, 0);
    if (DELETES > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
#else
#pragma cplusplus on
#include "game/battle/battle_terrain_record.h"

PORT_C_ENTRY void *TerrainDestroy(void *OBJECT, s16 DELETES) {
  Terrain80167050 *TERRAIN = static_cast<Terrain80167050 *>(OBJECT);
  if (DELETES > 0) {
    delete TERRAIN;
  } else if (TERRAIN != NULL) {
    TERRAIN->~Terrain80167050();
  }
  return OBJECT;
}
#endif
