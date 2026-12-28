#include "m2c/m2c_prelude.h"
#include "game/map/map_light_work.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/GCamera.h"

// puts the two lights back that MapLightInit has kept, and the units back under them
PORT_C_ENTRY void MapLightKill(MapLightProc *PROC) {
  s32 i;
#ifdef __MWERKS__
  MapLightProc *VIEW;
#else
  void **ITEM;
#endif
  LightCopy(LightGet(1), LightGet(0));
  LightCopy(LightGet(3), LightGet(2));
#ifdef __MWERKS__
  VIEW = PROC;
  for (i = 0; i < PROC->W.COUNT; i++) {
    UnitSetLight((sptr)VIEW->W.ITEMS[0], 0, 0);
    VIEW = (MapLightProc *)((u8 *)VIEW + sizeof(VIEW->W.ITEMS[0]));
  }
#else
  ITEM = PROC->W.ITEMS;
  for (i = 0; i < PROC->W.COUNT; i++) {
    UnitSetLight((sptr)*ITEM++, 0, 0);
  }
#endif
}
