#include "m2c/m2c_prelude.h"
#include "game/gfx/thp_queues.h"
#include "game/proto/gfx_functions.h"
#ifdef PORT_GAME_SDK
void GXDrawDone(void);
#endif

static inline void *pop_used_textures(void) {
  OSMessage MESSAGE;

  if (OSReceiveMessage(&THPUsedTextureQueue, &MESSAGE, OS_MESSAGE_NOBLOCK) == 1) {
    return MESSAGE;
  }
  return NULL;
}

// waits for the graphics chip, after which the pictures of the frames before are free again
void THPPlayerDrawDone(void) {
  void *TEXTURES;

  GXDrawDone();
  if (THPInitialized != 0) {
    for (;;) {
      TEXTURES = pop_used_textures();
      if (TEXTURES == NULL) {
        break;
      }
      PushFreeTextureSet(TEXTURES);
    }
  }
}
