#include "m2c/m2c_prelude.h"
#ifdef PORT_AURORA
#include "game/port_runtime.h"
#endif
#include "game/gfx/thp_queues.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/thp_player.h"
#include "game/proto/thp_video_decode.h"
#pragma force_active off
#pragma use_lmw_stmw on

// the thread that decodes the pictures of a movie, from the player in the sdk (THPVideoDecode.c)

#ifdef PORT_GAME_SDK
s32 THPVideoDecode(void *DATA, void *Y, void *U, void *V, void *WORK);
#endif

#define STACK_SIZE 0x1000

OSThread THPVideoThread;
static u8 STACK[STACK_SIZE];
OSMessageQueue THPFreeTextureQueue;
OSMessageQueue THPDecodedTextureQueue;
static OSMessage FREE_MESSAGES[THP_TEXTURE_SETS];
static OSMessage DECODED_MESSAGES[THP_TEXTURE_SETS];
// whether there is a thread, and whether THPPlayerPrepare still waits for the first picture
extern s32 THPVideoThreadCreated;
extern s32 THPVideoFirst;

// keeps them in this order, the function itself is stripped
static void order_pad(void **P) {
  P[0] = &THPVideoThread;
  P[1] = STACK;
  P[2] = &THPFreeTextureQueue;
  P[3] = &THPDecodedTextureQueue;
  P[4] = FREE_MESSAGES;
  P[5] = DECODED_MESSAGES;
}

// makes the picture of a frame, and gives how many frames the thread has to leave out to keep up with the sound
static inline u32 decode_picture(THPReadBuffer *READ) {
  THPTextureSet *TEXTURES;
  u32 i;
  u32 BEHIND;
  PORT_BE32(u32) *COMPONENT_SIZE;
  u8 *DATA;
  OSMessage MESSAGE;

  BEHIND = 0;
  COMPONENT_SIZE = ((ThpFrame *)READ->ptr)->SIZES;
  DATA = READ->ptr + THPActivePlayer.compInfo.numComponents * 4 + 8; // rule: bytes thp frame header precedes the component sizes
#ifdef PORT_AURORA
  if (!OSReceiveMessage(&THPFreeTextureQueue, &MESSAGE, OS_MESSAGE_BLOCK)) return 0;
#else
  OSReceiveMessage(&THPFreeTextureQueue, &MESSAGE, OS_MESSAGE_BLOCK);
#endif
  TEXTURES = MESSAGE;
  for (i = 0; i < THPActivePlayer.compInfo.numComponents; i++) {
    switch (THPActivePlayer.compInfo.frameComp[i]) {
    case THP_COMPONENT_VIDEO:
      THPActivePlayer.videoError = THPVideoDecode(DATA, TEXTURES->ytexture, TEXTURES->utexture, TEXTURES->vtexture, THPActivePlayer.thpWork);
      if (THPActivePlayer.videoError) {
        if (THPVideoFirst) {
          PrepareReady(NULL);
          THPVideoFirst = 0;
        }
        OSSuspendThread(&THPVideoThread);
      }
      TEXTURES->frameNumber = READ->frameNumber;
      OSSendMessage(&THPDecodedTextureQueue, TEXTURES, OS_MESSAGE_BLOCK);
      {
        s32 SHOWN = THPActivePlayer.curVideoNumber + 1;
        s32 DECODED = THPActivePlayer.videoDecodeCount;
        BEHIND = DECODED < SHOWN ? SHOWN - DECODED : 0;
        THPActivePlayer.videoDecodeCount++;
      }
      break;
    }
    DATA += PORT_RD32(u32, *COMPONENT_SIZE);
    COMPONENT_SIZE++;
  }
  if (THPVideoFirst) {
    PrepareReady((void *)1);
    THPVideoFirst = 0;
  }
  return BEHIND;
}

#pragma force_active on

// VideoDecoderForOnMemory of the sdk, for a movie that is in memory as a whole. goes from frame to frame by their sizes
void *VideoDecoderForOnMemory(void *MOVIE) {
  THPReadBuffer FRAME;
  s32 SIZE;
  s32 NUMBER;
  u32 BEHIND;
  u32 PLACE;

  SIZE = THPActivePlayer.initReadSize;
  FRAME.ptr = MOVIE;
  NUMBER = 0;
  BEHIND = 0;
  for (;;) {
#ifdef PORT_AURORA
    if (fepor_thread_cancelled()) return NULL;
#endif
    if (THPActivePlayer.audioExist) {
      while (BEHIND != 0) {
        BEHIND--;
        THPActivePlayer.videoDecodeCount++;
        PLACE = (NUMBER + THPActivePlayer.initReadFrame) % THPActivePlayer.header.numFrames;
        if (PLACE == THPActivePlayer.header.numFrames - 1) {
          if (!(THPActivePlayer.playFlag & THP_LOOPS)) {
            break;
          }
          SIZE = (s32)PORT_RD32(u32, ((ThpFrame *)FRAME.ptr)->NEXT_SIZE);
          FRAME.ptr = THPActivePlayer.movieData;
        } else {
          s32 NEXT_SIZE = (s32)PORT_RD32(u32, ((ThpFrame *)FRAME.ptr)->NEXT_SIZE);
          FRAME.ptr += SIZE;
          SIZE = NEXT_SIZE;
        }
        NUMBER++;
      }
    }
    FRAME.frameNumber = NUMBER;
    BEHIND = decode_picture(&FRAME);
    PLACE = (NUMBER + THPActivePlayer.initReadFrame) % THPActivePlayer.header.numFrames;
    if (PLACE == THPActivePlayer.header.numFrames - 1) {
      if (THPActivePlayer.playFlag & THP_LOOPS) {
        SIZE = (s32)PORT_RD32(u32, ((ThpFrame *)FRAME.ptr)->NEXT_SIZE);
        FRAME.ptr = THPActivePlayer.movieData;
      } else {
        OSSuspendThread(&THPVideoThread);
      }
    } else {
      s32 NEXT_SIZE = (s32)PORT_RD32(u32, ((ThpFrame *)FRAME.ptr)->NEXT_SIZE);
      FRAME.ptr += SIZE;
      SIZE = NEXT_SIZE;
    }
    NUMBER++;
  }
}

// VideoDecoder of the sdk, takes the frames from the read thread. with sound it gets them after the audio thread is done with them
void *VideoDecoder(void *PARAMETER) {
  THPReadBuffer *READ;
  u32 BEHIND;
  u32 PLACE;

  BEHIND = 0;
  for (;;) {
#ifdef PORT_AURORA
    if (fepor_thread_cancelled()) return NULL;
#endif
    if (THPActivePlayer.audioExist) {
      // leaves frames out, but never the last one
      while (BEHIND != 0) {
        READ = PopReadedBuffer2();
#ifdef PORT_AURORA
        if (READ == NULL) return NULL;
#endif
        PLACE = (READ->frameNumber + THPActivePlayer.initReadFrame) % THPActivePlayer.header.numFrames;
        if (PLACE == THPActivePlayer.header.numFrames - 1 && !(THPActivePlayer.playFlag & THP_LOOPS)) {
          decode_picture(READ);
        }
        PushFreeReadBuffer(READ);
        THPActivePlayer.videoDecodeCount++;
        BEHIND--;
      }
    }
    if (THPActivePlayer.audioExist) {
      READ = PopReadedBuffer2();
    } else {
      READ = PopReadedBuffer();
    }
#ifdef PORT_AURORA
    if (READ == NULL) return NULL;
#endif
    BEHIND = decode_picture(READ);
    PushFreeReadBuffer(READ);
  }
}

void VideoDecodeThreadCancel(void) {
  if (THPVideoThreadCreated != 0) {
    OSCancelThread(&THPVideoThread);
#ifdef PORT_AURORA
    fepor_join_cancelled_thread(&THPVideoThread);
#endif
    THPVideoThreadCreated = 0;
  }
}

void VideoDecodeThreadStart(void) {
  if (THPVideoThreadCreated != 0) {
    OSResumeThread(&THPVideoThread);
  }
}

// MOVIE is NULL for one that is read while it plays
s32 CreateVideoDecodeThread(s32 PRIORITY, void *MOVIE) {
  if (MOVIE != NULL) {
    if (OSCreateThread(&THPVideoThread, VideoDecoderForOnMemory, MOVIE, STACK + STACK_SIZE, STACK_SIZE, PRIORITY, 1) == 0) {
      return 0;
    }
  } else {
    if (OSCreateThread(&THPVideoThread, VideoDecoder, NULL, STACK + STACK_SIZE, STACK_SIZE, PRIORITY, 1) == 0) {
      return 0;
    }
  }
  OSInitMessageQueue(&THPFreeTextureQueue, FREE_MESSAGES, THP_TEXTURE_SETS);
  OSInitMessageQueue(&THPDecodedTextureQueue, DECODED_MESSAGES, THP_TEXTURE_SETS);
  THPVideoThreadCreated = 1;
  THPVideoFirst = 1;
  return 1;
}
#pragma force_active off
