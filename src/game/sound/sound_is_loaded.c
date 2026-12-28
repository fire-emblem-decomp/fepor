#include "m2c/m2c_prelude.h"
#include "game/proto/sound_functions.h"
#include "game/system/sound_thread_flag.h"

// whether the sound thread has loaded its files
u8 SoundIsLoaded(void) {
  return lbl_80375458;
}
