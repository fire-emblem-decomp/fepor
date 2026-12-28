#include "m2c/m2c_prelude.h"
#include "game/gfx/thp_queues.h"
#include "game/proto/gfx_functions.h"

// PopReadedBuffer2 of the sdk, a frame whose audio is decoded already
void *PopReadedBuffer2(void) {
  OSMessage MESSAGE;

#ifdef PORT_AURORA
  if (!OSReceiveMessage(&THPReadedQueue2, &MESSAGE, OS_MESSAGE_BLOCK)) return NULL;
#else
  OSReceiveMessage(&THPReadedQueue2, &MESSAGE, OS_MESSAGE_BLOCK);
#endif
  return MESSAGE;
}
