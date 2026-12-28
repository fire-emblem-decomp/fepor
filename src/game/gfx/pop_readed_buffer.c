#include "m2c/m2c_prelude.h"
#include "game/gfx/thp_queues.h"
#include "game/proto/gfx_functions.h"

// PopReadedBuffer of the sdk, the next frame from the disc
void *PopReadedBuffer(void) {
  OSMessage MESSAGE;

#ifdef PORT_AURORA
  if (!OSReceiveMessage(&THPReadedQueue, &MESSAGE, OS_MESSAGE_BLOCK)) return NULL;
#else
  OSReceiveMessage(&THPReadedQueue, &MESSAGE, OS_MESSAGE_BLOCK);
#endif
  return MESSAGE;
}
