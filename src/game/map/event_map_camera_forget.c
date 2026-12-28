#include "m2c/m2c_prelude.h"
#include "game/map/saved_map_camera.h"

// at the start of the game no camera of the map is kept (CopyMapCamera)
void EventMapCameraForget(void) {
  SavedMapCamera.valid = 0;
}

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const EventMapCameraForget__ctor = (void *)EventMapCameraForget;
