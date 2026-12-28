#include "m2c/m2c_prelude.h"
#include "game/map/map_quake_work.h"

#include "game/vec3.h"
extern const Vec lbl_802832D0;

// a quake ends, the camera is where it was
void MapQuakeKill(MapQuakeProc *QUAKE) {
  Vec STILL = lbl_802832D0;
  V8028E0F4 *CAMERA = QUAKE->W.CAMERA;
  CAMERA->OFFSET.x = STILL.x;
  CAMERA->OFFSET.y = STILL.y;
  CAMERA->OFFSET.z = STILL.z;
}
