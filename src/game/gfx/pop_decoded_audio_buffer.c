#include "m2c/m2c_prelude.h"
#include "game/gfx/thp_queues.h"
#include "game/proto/gfx_functions.h"

// PopDecodedAudioBuffer of the sdk. without waiting it gives NULL when there is none
void *PopDecodedAudioBuffer(s32 FLAGS) {
  OSMessage MESSAGE;

  if (OSReceiveMessage(&THPDecodedAudioQueue, &MESSAGE, FLAGS) == 1) {
    return MESSAGE;
  }
  return NULL;
}
