#include "m2c/m2c_prelude.h"
#include "game/proto/sound_functions.h"
#include "game/proto/disc_file_queue.h"

#ifdef PORT_GAME_SDK
M2C_UNK OSYieldThread();
#endif

// the thread of the file queue
void DiscFileQueueMain(void) {
  while (1) {
    DiscFileQueueRun();
    OSYieldThread();
  }
}
