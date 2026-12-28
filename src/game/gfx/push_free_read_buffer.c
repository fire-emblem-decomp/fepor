#include "m2c/m2c_prelude.h"
#include "game/gfx/thp_queues.h"
#include "game/proto/gfx_functions.h"

// PushFreeReadBuffer of the sdk
void PushFreeReadBuffer(void *BUFFER) {
  OSSendMessage(&THPFreeReadQueue, BUFFER, OS_MESSAGE_BLOCK);
}
