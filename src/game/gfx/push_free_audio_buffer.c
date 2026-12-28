#include "m2c/m2c_prelude.h"
#include "game/gfx/thp_queues.h"
#include "game/proto/gfx_functions.h"

// PushFreeAudioBuffer of the sdk
void PushFreeAudioBuffer(void *BUFFER) {
  OSSendMessage(&THPFreeAudioQueue, BUFFER, OS_MESSAGE_NOBLOCK);
}
