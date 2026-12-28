#include "m2c/m2c_prelude.h"
#include "game/gfx/thp_queues.h"
#include "game/proto/gfx_functions.h"

// PushReadedBuffer2 of the sdk, the audio of the frame is decoded
void PushReadedBuffer2(void *BUFFER) {
  OSSendMessage(&THPReadedQueue2, BUFFER, OS_MESSAGE_BLOCK);
}
