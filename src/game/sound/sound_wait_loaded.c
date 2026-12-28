#include "m2c/m2c_prelude.h"
#include "game/system/sound_thread_flag.h"

#ifdef PORT_GAME_SDK
void OSYieldThread(void);
#endif

// waits for the files of the sound thread
void SoundWaitLoaded(void) {
  while (lbl_80375458 == 0) {
    OSYieldThread();
  }
}
