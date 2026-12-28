#include "m2c/m2c_prelude.h"
#include "game/map/map_light_work.h"
#include "game/proto/GCamera.h"

// keeps the two lights of the map as they are, lights 1 and 3 are the copies
void MapLightInit(MapLightProc *PROC) {
  LightCopy(LightGet(0), LightGet(1));
  LightCopy(LightGet(2), LightGet(3));
  PROC->W.CURRENT = 100;
  PROC->W.FROM = 100;
  PROC->W.COUNT = 0;
}
