#include "m2c/m2c_prelude.h"
#include "game/gfx/thp_queues.h"
#include "game/proto/gfx_functions.h"

// PushFreeTextureSet of the sdk
void PushFreeTextureSet(void *TEXTURES) {
  OSSendMessage(&THPFreeTextureQueue, TEXTURES, OS_MESSAGE_NOBLOCK);
}
