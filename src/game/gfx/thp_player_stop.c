#include "m2c/m2c_prelude.h"
#include "game/gfx/thp_retrace_callback.h"
#include "game/gfx/thp_queues.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/thp_audio_decode.h"
#include "game/proto/thp_read.h"
#include "game/proto/thp_video_decode.h"
#ifdef PORT_GAME_SDK
s32 DVDCancel(void *REQUEST);
void VISetPostRetraceCallback(void *CALLBACK);
#endif

static inline void *pop_used_textures(void) {
  OSMessage MESSAGE;

  if (OSReceiveMessage(&THPUsedTextureQueue, &MESSAGE, OS_MESSAGE_NOBLOCK) == 1) {
    return MESSAGE;
  }
  return NULL;
}

// ends the threads and empties the queue of the pictures
void THPPlayerStop(void) {
  void *TEXTURES;

  if (THPActivePlayer.open && THPActivePlayer.state) {
    THPActivePlayer.state = THPActivePlayer.internalState = THP_STATE_STOPPED;
    VISetPostRetraceCallback(THPOldVIPostCallback);
    if (!THPActivePlayer.onMemory) {
#ifdef PORT_GAME_SDK
      DVDCancel(&THPActivePlayer);
#else
      DVDCancel(&THPActivePlayer.fileInfo.cb);
#endif
      ReadThreadCancel();
    }
    VideoDecodeThreadCancel();
    if (THPActivePlayer.audioExist) {
      AudioDecodeThreadCancel();
    }
    while (1) {
      TEXTURES = pop_used_textures();
      if (TEXTURES == NULL) {
        break;
      }
    }
    THPActivePlayer.rampCount = 0;
    THPActivePlayer.curVolume = THPActivePlayer.targetVolume;
    THPActivePlayer.dvdError = 0;
    THPActivePlayer.videoError = 0;
  }
}
