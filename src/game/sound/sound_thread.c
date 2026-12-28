#include "m2c/m2c_prelude.h"
#include "game/proto/sound_functions.h"
#include "game/proto/sound_manager.h"
#include "game/system/sound_thread_flag.h"

#ifdef PORT_GAME_SDK
M2C_UNK OSResumeThread(struct OSThread *);
M2C_UNK OSSuspendThread(struct OSThread *);
M2C_UNK VIWaitForRetrace();
#endif

// the sound thread: loads the files of the sound and then moves the sound on with every retrace, while the game's own thread
// stands still
void SoundThread(void) {
  SoundLoad();
  lbl_80375458 = 1;
loop_1:
#ifndef PORT_AURORA
  OSSuspendThread(lbl_80375454);
#endif
  SoundTick();
#ifndef PORT_AURORA
  OSResumeThread(lbl_80375454);
#endif
  VIWaitForRetrace();
  goto loop_1;
}
