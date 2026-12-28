#include "m2c/m2c_prelude.h"
#include "game/map/map_quake_work.h"
#include "game/proto/map_camera.h"

void MapQuakeInit(MapQuakeProc *QUAKE) {
  QUAKE->W.FRAME = 0;
  QUAKE->W.CAMERA = MapCameraGet();
}
