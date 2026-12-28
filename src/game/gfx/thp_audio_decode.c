#include "m2c/m2c_prelude.h"
#ifdef PORT_AURORA
#include "game/port_runtime.h"
#endif
#include "game/gfx/thp_queues.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/thp_audio_decode.h"
#pragma force_active off
#pragma use_lmw_stmw on

// the thread that decodes the sound of a movie, from the player in the sdk (THPAudioDecode.c)

#ifdef PORT_GAME_SDK
u32 THPAudioDecode(void *SAMPLES, u8 *DATA, s32 FLAGS);
#endif

#define STACK_SIZE 0x1000

OSThread THPAudioThread;
static u8 STACK[STACK_SIZE];
OSMessageQueue THPFreeAudioQueue;
OSMessageQueue THPDecodedAudioQueue;
static OSMessage FREE_MESSAGES[THP_AUDIO_BUFFERS];
static OSMessage DECODED_MESSAGES[THP_AUDIO_BUFFERS];
static u8 PAD80344700[0x18];
// whether there is a thread
extern s32 THPAudioThreadCreated;

// keeps them in this order, the function itself is stripped
static void order_pad(void **P) {
  P[0] = &THPAudioThread;
  P[1] = STACK;
  P[2] = &THPFreeAudioQueue;
  P[3] = &THPDecodedAudioQueue;
  P[4] = FREE_MESSAGES;
  P[5] = DECODED_MESSAGES;
  P[6] = PAD80344700;
}

#pragma force_active on

// AudioDecoderForOnMemory of the sdk, for a movie that is in memory as a whole. goes from frame to frame by their sizes
void *AudioDecoderForOnMemory(void *MOVIE) {
  ThpFrame *FRAME;
  s32 SIZE;
  s32 NUMBER;
  u8 *DATA;
  PORT_BE32(u32) *COMPONENT_SIZE;
  THPAudioBuffer *BUFFER;
  OSMessage MESSAGE;
  u32 i;
  s32 VALUE;

  FRAME = MOVIE;
  NUMBER = 0;
  SIZE = THPActivePlayer.initReadSize;
  for (;;) {
#ifdef PORT_AURORA
    if (fepor_thread_cancelled()) return NULL;
#endif
    COMPONENT_SIZE = FRAME->SIZES;
    DATA = (u8 *)FRAME + THPActivePlayer.compInfo.numComponents * 4 + 8; // rule: bytes thp frame header precedes the component sizes
#ifdef PORT_AURORA
    if (!OSReceiveMessage(&THPFreeAudioQueue, &MESSAGE, OS_MESSAGE_BLOCK)) return NULL;
#else
    OSReceiveMessage(&THPFreeAudioQueue, &MESSAGE, OS_MESSAGE_BLOCK);
#endif
    BUFFER = MESSAGE;
    for (i = 0; i < THPActivePlayer.compInfo.numComponents; i++) {
      switch (THPActivePlayer.compInfo.frameComp[i]) {
      case THP_COMPONENT_AUDIO:
        BUFFER->validSample = THPAudioDecode(BUFFER->buffer, DATA + PORT_RD32(u32, *COMPONENT_SIZE) * THPActivePlayer.curAudioTrack, 0);
        BUFFER->curPtr = BUFFER->buffer;
        OSSendMessage(&THPDecodedAudioQueue, BUFFER, OS_MESSAGE_BLOCK);
        goto DECODED;
      }
      DATA += PORT_RD32(u32, *COMPONENT_SIZE);
      COMPONENT_SIZE++;
    }
  DECODED:
    VALUE = (NUMBER + THPActivePlayer.initReadFrame) % THPActivePlayer.header.numFrames;
    if (VALUE == THPActivePlayer.header.numFrames - 1) {
      if (THPActivePlayer.playFlag & THP_LOOPS) {
        SIZE = (s32)PORT_RD32(u32, FRAME->NEXT_SIZE);
        FRAME = (ThpFrame *)THPActivePlayer.movieData;
      } else {
        OSSuspendThread(&THPAudioThread);
      }
    } else {
      VALUE = (s32)PORT_RD32(u32, FRAME->NEXT_SIZE);
      FRAME = (ThpFrame *)((u8 *)FRAME + SIZE);
      SIZE = VALUE;
    }
    NUMBER++;
  }
}

// AudioDecoder of the sdk, takes the frames from the read thread
void *AudioDecoder(void *PARAMETER) {
  u8 *DATA;
  PORT_BE32(u32) *COMPONENT_SIZE;
  THPAudioBuffer *BUFFER;
  OSMessage MESSAGE;
  s32 i;
  THPReadBuffer *READ;

  for (;;) {
    READ = PopReadedBuffer();
#ifdef PORT_AURORA
    if (READ == NULL) return NULL;
#endif
    COMPONENT_SIZE = ((ThpFrame *)READ->ptr)->SIZES;
    DATA = READ->ptr + THPActivePlayer.compInfo.numComponents * 4 + 8; // rule: bytes thp frame header precedes the component sizes
#ifdef PORT_AURORA
    if (!OSReceiveMessage(&THPFreeAudioQueue, &MESSAGE, OS_MESSAGE_BLOCK)) return NULL;
#else
    OSReceiveMessage(&THPFreeAudioQueue, &MESSAGE, OS_MESSAGE_BLOCK);
#endif
    BUFFER = MESSAGE;
    for (i = 0; i < THPActivePlayer.compInfo.numComponents; i++) {
      switch (THPActivePlayer.compInfo.frameComp[i]) {
      case THP_COMPONENT_AUDIO:
        BUFFER->validSample = THPAudioDecode(BUFFER->buffer, DATA + PORT_RD32(u32, *COMPONENT_SIZE) * THPActivePlayer.curAudioTrack, 0);
        BUFFER->curPtr = BUFFER->buffer;
        OSSendMessage(&THPDecodedAudioQueue, BUFFER, OS_MESSAGE_BLOCK);
        goto DECODED;
      }
      DATA += PORT_RD32(u32, *COMPONENT_SIZE);
      COMPONENT_SIZE++;
    }
  DECODED:
    PushReadedBuffer2(READ);
  }
}

void AudioDecodeThreadCancel(void) {
  if (THPAudioThreadCreated != 0) {
    OSCancelThread(&THPAudioThread);
#ifdef PORT_AURORA
    fepor_join_cancelled_thread(&THPAudioThread);
#endif
    THPAudioThreadCreated = 0;
  }
}

void AudioDecodeThreadStart(void) {
  if (THPAudioThreadCreated != 0) {
    OSResumeThread(&THPAudioThread);
  }
}

// MOVIE is NULL for one that is read while it plays
s32 CreateAudioDecodeThread(s32 PRIORITY, void *MOVIE) {
  if (MOVIE != NULL) {
    if (OSCreateThread(&THPAudioThread, AudioDecoderForOnMemory, MOVIE, STACK + STACK_SIZE, STACK_SIZE, PRIORITY, 1) == 0) {
      return 0;
    }
  } else {
    if (OSCreateThread(&THPAudioThread, AudioDecoder, NULL, STACK + STACK_SIZE, STACK_SIZE, PRIORITY, 1) == 0) {
      return 0;
    }
  }
  OSInitMessageQueue(&THPFreeAudioQueue, FREE_MESSAGES, THP_AUDIO_BUFFERS);
  OSInitMessageQueue(&THPDecodedAudioQueue, DECODED_MESSAGES, THP_AUDIO_BUFFERS);
  THPAudioThreadCreated = 1;
  return 1;
}
#pragma force_active off
