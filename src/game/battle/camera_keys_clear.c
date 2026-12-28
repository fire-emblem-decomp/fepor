#include "m2c/m2c_prelude.h"
#include "game/battle/camera_anime_widget.h"

// empties the keys of a camera movement. the loop is where each would be destroyed, a key has nothing to do for that
void CameraKeysClear(Vec801CE440 *KEYS) {
  Key801CE440 *KEY;
  for (KEY = KEYS->DATA + KEYS->SIZE; KEY > KEYS->DATA; KEY--) {
  }
  KEYS->SIZE = 0;
}
