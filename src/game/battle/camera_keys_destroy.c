#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/proto/battle_functions.h"
#include "game/battle/camera_anime_widget.h"
#ifdef __MWERKS__
void __dl__FPv(void *BLOCK);
#endif
void CameraKeysClear(Vec801CE440 *KEYS);

// the destructor of the keys of a camera movement
void *CameraKeysDestroy(void *OBJECT, s16 FLAGS) {
  Vec801CE440 *KEYS = (Vec801CE440 *)OBJECT;
  if (OBJECT != NULL) {
    CameraKeysClear(KEYS);
    if (KEYS->DATA != NULL) {
      __dl__FPv(KEYS->DATA);
    }
    if (FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
