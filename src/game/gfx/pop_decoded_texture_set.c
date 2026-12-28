#include "m2c/m2c_prelude.h"
#include "game/gfx/thp_queues.h"
#include "game/proto/gfx_functions.h"

// PopDecodedTextureSet of the sdk
void *PopDecodedTextureSet(s32 FLAGS) {
  OSMessage MESSAGE;

  if (OSReceiveMessage(&THPDecodedTextureQueue, &MESSAGE, FLAGS) == 1) {
    return MESSAGE;
  }
  return NULL;
}
