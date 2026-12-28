#include "m2c/m2c_prelude.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#define DVDOpen fepor_dvd_open
#define DVDReadPrio fepor_dvd_read_prio
#endif
#include "game/gfx/thp_old_audio_callback.h"
#include "game/gfx/thp_sound_buffers.h"
#include "game/gfx/thp_retrace_callback.h"
#include "game/port_card.h"
#include "game/gfx/thp_queues.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/thp_audio_decode.h"
#include "game/proto/thp_play_control.h"
#include "game/proto/thp_player.h"
#include "game/proto/thp_read.h"
#include "game/proto/thp_video_decode.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the player of the thp movies, with the names it has in the sdk (THPPlayer.c). THPPlayerInit, Open, CalcNeedMemory, SetBuffer,
// Prepare and Play come one after the other

#ifdef PORT_GAME_SDK
void AIInitDMA(u32 start_addr, u32 length);
void (*AIRegisterDMACallback(void (*cb)(void)))(void);
void AIStartDMA(void);
void DCFlushRange(void *addr, u32 nbytes);
void DCInvalidateRange(void *addr, u32 nbytes);
void DVDClose(void *fileInfo);
s32 DVDOpen(const char *fileName, void *fileInfo);
s32 DVDReadPrio(void *fileInfo, void *addr, s32 length, s32 offset, s32 prio);
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 level);
s32 THPInit(void);
void *VISetPostRetraceCallback(void (*cb)(u32));
void *memcpy(void *dst, const void *src, u32 n);
void *memset(void *dst, s32 c, u32 n);
s32 strcmp(const char *a, const char *b);
#endif

#define ROUND32(x) (((x) + 0x1f) & ~0x1f)
#define THREAD_PRIORITY_AUDIO 12
#define THREAD_PRIORITY_VIDEO 16
#define THREAD_PRIORITY_READ 8

extern void *THPPrepareMessage;
// 127.0f
extern const f32 lbl_8037A12C;

THPPlayer THPActivePlayer;
// what is read from the head of the file goes through here
u32 THPWorkBuffer[16];
OSMessageQueue THPPrepareQueue;
OSMessageQueue THPUsedTextureQueue;
static OSMessage lbl_80344980[8];
u8 THPSoundBuffer[2 * THP_SOUND_BUFFER_SIZE];
#ifndef PORT_GAME_SDK
AIDCallback THPOldAIDCallback;
#endif

// keeps them in this order, the function itself is stripped
static void order_pad(void **P) {
  P[0] = &THPActivePlayer;
  P[1] = THPWorkBuffer;
  P[2] = &THPPrepareQueue;
  P[3] = &THPUsedTextureQueue;
  P[4] = lbl_80344980;
  P[5] = THPSoundBuffer;
}

static inline void InitAllMessageQueue(void) {
  s32 i;
  if (!THPActivePlayer.onMemory) {
    for (i = 0; i < THP_READ_BUFFERS; i++) {
      PushFreeReadBuffer(&THPActivePlayer.readBuffer[i]);
    }
  }
  for (i = 0; i < THP_TEXTURE_SETS; i++) {
    PushFreeTextureSet(&THPActivePlayer.textureSet[i]);
  }
  if (THPActivePlayer.audioExist) {
    for (i = 0; i < THP_AUDIO_BUFFERS; i++) {
      PushFreeAudioBuffer(&THPActivePlayer.audioBuffer[i]);
    }
  }
  OSInitMessageQueue(&THPPrepareQueue, &THPPrepareMessage, 1);
}

#ifndef __MWERKS__
PORT_C_ENTRY u8 port_movie_showing(void) { return THPActivePlayer.open && THPActivePlayer.dispTextureSet != NULL; }

// a movie without a table of frame offsets can still start late, each frame begins with the size of the next one
static s32 port_movie_seek(s32 FRAME) {
  const s32 START = THPActivePlayer.header.movieDataOffsets;
  u32 OFFSET = 0;
  u32 SIZE = THPActivePlayer.header.firstFrameSize;
  if (FRAME >= (s32)THPActivePlayer.header.numFrames) {
    return 0;
  }
  for (s32 i = 0; i < FRAME; i++) {
    if (DVDReadPrio(&THPActivePlayer.fileInfo, THPWorkBuffer, 0x20, START + OFFSET, 2) < 0) {
      return 0;
    }
    OFFSET += SIZE;
    SIZE = port_get_be32(&THPWorkBuffer[0]);
  }
  THPActivePlayer.initOffset = START + OFFSET;
  THPActivePlayer.initReadSize = SIZE;
  THPActivePlayer.initReadFrame = FRAME;
  return 1;
}
#endif

#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// starts the threads at a frame and waits until its picture is there. flag 1 for a movie that goes round
s32 THPPlayerPrepare(s32 frame, u8 flag, s32 audioTrack) {
  u8 *threadData;
  OSMessage msg;

  if (THPActivePlayer.open && THPActivePlayer.state == THP_STATE_STOPPED) {
#ifndef __MWERKS__
    if (frame > 0 && THPActivePlayer.header.offsetDataOffsets == 0) {
      if (!port_movie_seek(frame)) {
        return 0;
      }
    } else
#endif
    if (frame > 0) {
      if (THPActivePlayer.header.offsetDataOffsets == 0) {
        return 0;
      }
      if (THPActivePlayer.header.numFrames > frame) {
        if (DVDReadPrio(&THPActivePlayer.fileInfo, THPWorkBuffer, 0x20, THPActivePlayer.header.offsetDataOffsets + (frame - 1) * 4, 2) < 0) {
          return 0;
        }
#ifdef __MWERKS__
        THPActivePlayer.initOffset = THPActivePlayer.header.movieDataOffsets + THPWorkBuffer[0];
        THPActivePlayer.initReadFrame = frame;
        THPActivePlayer.initReadSize = THPWorkBuffer[1] - THPWorkBuffer[0];
#else
        u32 START_OFFSET = port_get_be32(&THPWorkBuffer[0]);
        THPActivePlayer.initOffset = THPActivePlayer.header.movieDataOffsets + START_OFFSET;
        THPActivePlayer.initReadFrame = frame;
        THPActivePlayer.initReadSize = port_get_be32(&THPWorkBuffer[1]) - START_OFFSET;
#endif
      } else {
        return 0;
      }
    } else {
      THPActivePlayer.initOffset = THPActivePlayer.header.movieDataOffsets;
      THPActivePlayer.initReadSize = THPActivePlayer.header.firstFrameSize;
      THPActivePlayer.initReadFrame = frame;
    }

    if (THPActivePlayer.audioExist) {
      if (audioTrack < 0 || audioTrack >= THPActivePlayer.audioInfo.sndNumTracks) {
        return 0;
      }
      THPActivePlayer.curAudioTrack = audioTrack;
    }

    THPActivePlayer.playFlag = flag & THP_LOOPS;
    THPActivePlayer.videoDecodeCount = 0;

    if (THPActivePlayer.onMemory) {
      if (DVDReadPrio(&THPActivePlayer.fileInfo, THPActivePlayer.movieData, THPActivePlayer.header.movieDataSize, THPActivePlayer.header.movieDataOffsets, 2) < 0) {
        return 0;
      }
      threadData = THPActivePlayer.movieData + THPActivePlayer.initOffset - THPActivePlayer.header.movieDataOffsets;
      CreateVideoDecodeThread(THREAD_PRIORITY_VIDEO, threadData);
      if (THPActivePlayer.audioExist) {
        CreateAudioDecodeThread(THREAD_PRIORITY_AUDIO, threadData);
      }
    } else {
      CreateVideoDecodeThread(THREAD_PRIORITY_VIDEO, NULL);
      if (THPActivePlayer.audioExist) {
        CreateAudioDecodeThread(THREAD_PRIORITY_AUDIO, NULL);
      }
      CreateReadThread(THREAD_PRIORITY_READ);
    }

    THPActivePlayer.curVideoNumber = -1;
    THPActivePlayer.curAudioNumber = 0;
    InitAllMessageQueue();
    VideoDecodeThreadStart();
    if (THPActivePlayer.audioExist) {
      AudioDecodeThreadStart();
    }
    if (THPActivePlayer.onMemory == 0) {
      ReadThreadStart();
    }

    OSReceiveMessage(&THPPrepareQueue, &msg, OS_MESSAGE_BLOCK);
    if ((sptr)msg == 0) {
      return 0;
    }

    THPActivePlayer.state = THP_STATE_PREPARED;
    THPActivePlayer.internalState = THP_STATE_STOPPED;
    THPActivePlayer.dispTextureSet = NULL;
    THPActivePlayer.playAudioBuffer = NULL;
    THPOldVIPostCallback = (VIRetraceCallback)VISetPostRetraceCallback(THPPlayControl);
    return 1;
  }
  return 0;
}
#pragma pop

#pragma force_active on
// PrepareReady of the sdk, ready is NULL when the first frame can't be made
void PrepareReady(void *ready) {
  OSSendMessage(&THPPrepareQueue, ready, OS_MESSAGE_BLOCK);
}

#pragma push
#pragma use_lmw_stmw on
// divides the memory of the caller up
s32 THPPlayerSetBuffer(u8 *buffer) {
  u32 i;
  u8 *ptr;
  u32 ysize;
  u32 uvsize;

  if (THPActivePlayer.open && THPActivePlayer.state == THP_STATE_STOPPED) {
    ptr = buffer;
    if (THPActivePlayer.onMemory) {
      THPActivePlayer.movieData = buffer;
      ptr += THPActivePlayer.header.movieDataSize;
    } else {
      for (i = 0; i < THP_READ_BUFFERS; i++) {
        THPActivePlayer.readBuffer[i].ptr = ptr;
        ptr += ROUND32(THPActivePlayer.header.bufSize);
      }
    }
    ysize = ROUND32(THPActivePlayer.videoInfo.xSize * THPActivePlayer.videoInfo.ySize);
    uvsize = ROUND32(THPActivePlayer.videoInfo.xSize * THPActivePlayer.videoInfo.ySize / 4);
    for (i = 0; i < THP_TEXTURE_SETS; i++) {
      THPActivePlayer.textureSet[i].ytexture = ptr;
      DCInvalidateRange(ptr, ysize);
      ptr += ysize;
      THPActivePlayer.textureSet[i].utexture = ptr;
      DCInvalidateRange(ptr, uvsize);
      ptr += uvsize;
      THPActivePlayer.textureSet[i].vtexture = ptr;
      DCInvalidateRange(ptr, uvsize);
      ptr += uvsize;
    }
    if (THPActivePlayer.audioExist) {
      for (i = 0; i < THP_AUDIO_BUFFERS; i++) {
        THPActivePlayer.audioBuffer[i].buffer = (s16 *)ptr;
        THPActivePlayer.audioBuffer[i].curPtr = (s16 *)ptr;
        THPActivePlayer.audioBuffer[i].validSample = 0;
        ptr += ROUND32(THPActivePlayer.header.audioMaxSamples * 4);
      }
    }
    THPActivePlayer.thpWork = ptr;
    return 1;
  }
  return 0;
}
#pragma pop

u32 THPPlayerCalcNeedMemory(void) {
  u32 size;
  u32 ysize;
  u32 uvsize;

  if (THPActivePlayer.open != 0) {
    if (THPActivePlayer.onMemory != 0) {
      size = ROUND32(THPActivePlayer.header.movieDataSize);
    } else {
      size = ROUND32(THPActivePlayer.header.bufSize) * THP_READ_BUFFERS;
    }
    ysize = THPActivePlayer.videoInfo.xSize * THPActivePlayer.videoInfo.ySize;
    uvsize = ysize >> 2;
    size += ROUND32(ysize) * THP_TEXTURE_SETS;
    size += ROUND32(uvsize) * THP_TEXTURE_SETS;
    size += ROUND32(uvsize) * THP_TEXTURE_SETS;
    if (THPActivePlayer.audioExist) {
      size += ROUND32(THPActivePlayer.header.audioMaxSamples * 4) * THP_AUDIO_BUFFERS;
    }
    return size + 0x1000;
  }
  return 0;
}

s32 THPPlayerClose(void) {
  THPPlayer *player = &THPActivePlayer;
  if (player->open != 0 && player->state == THP_STATE_STOPPED) {
    player->open = 0;
    DVDClose(&player->fileInfo);
    return 1;
  }
  return 0;
}

#pragma push
#pragma use_lmw_stmw on
// reads the head of the file and what is in it
s32 THPPlayerOpen(const char *fileName, s32 onMemory) {
  s32 offset;
  s32 i;

  if (THPInitialized == 0) {
    return 0;
  }
  if (THPActivePlayer.open) {
    return 0;
  }
  memset(&THPActivePlayer.videoInfo, 0, sizeof(THPActivePlayer.videoInfo));
  memset(&THPActivePlayer.audioInfo, 0, sizeof(THPActivePlayer.audioInfo));
  if (DVDOpen(fileName, &THPActivePlayer.fileInfo) == 0) {
    return 0;
  }
  if (DVDReadPrio(&THPActivePlayer.fileInfo, THPWorkBuffer, 0x40, 0, 2) < 0) {
    DVDClose(&THPActivePlayer.fileInfo);
    return 0;
  }
  memcpy(&THPActivePlayer.header.magic, THPWorkBuffer, sizeof(THPHeader));
#ifndef __MWERKS__
  {
    THPHeader *HEADER = &THPActivePlayer.header;
    HEADER->version = port_get_be32(&HEADER->version);
    HEADER->bufSize = port_get_be32(&HEADER->bufSize);
    HEADER->audioMaxSamples = port_get_be32(&HEADER->audioMaxSamples);
    {
      u32 BITS = port_get_be32(&HEADER->frameRate);
      memcpy(&HEADER->frameRate, &BITS, sizeof(BITS));
    }
    HEADER->numFrames = port_get_be32(&HEADER->numFrames);
    HEADER->firstFrameSize = port_get_be32(&HEADER->firstFrameSize);
    HEADER->movieDataSize = port_get_be32(&HEADER->movieDataSize);
    HEADER->compInfoDataOffsets = port_get_be32(&HEADER->compInfoDataOffsets);
    HEADER->offsetDataOffsets = port_get_be32(&HEADER->offsetDataOffsets);
    HEADER->movieDataOffsets = port_get_be32(&HEADER->movieDataOffsets);
    HEADER->finalFrameDataOffsets = port_get_be32(&HEADER->finalFrameDataOffsets);
  }
#endif
  if (strcmp(THPActivePlayer.header.magic, "THP") != 0) {
    DVDClose(&THPActivePlayer.fileInfo);
    return 0;
  }
  if (THPActivePlayer.header.version != 0x11000) {
    DVDClose(&THPActivePlayer.fileInfo);
    return 0;
  }
  offset = THPActivePlayer.header.compInfoDataOffsets;
  if (DVDReadPrio(&THPActivePlayer.fileInfo, THPWorkBuffer, 0x20, offset, 2) < 0) {
    DVDClose(&THPActivePlayer.fileInfo);
    return 0;
  }
  memcpy(&THPActivePlayer.compInfo, THPWorkBuffer, sizeof(THPFrameCompInfo));
#ifndef __MWERKS__
  THPActivePlayer.compInfo.numComponents = port_get_be32(THPWorkBuffer);
#endif
  offset += sizeof(THPFrameCompInfo);
  THPActivePlayer.audioExist = 0;
  for (i = 0; i < THPActivePlayer.compInfo.numComponents; i++) {
    switch (THPActivePlayer.compInfo.frameComp[i]) {
    case THP_COMPONENT_VIDEO:
      if (DVDReadPrio(&THPActivePlayer.fileInfo, THPWorkBuffer, 0x20, offset, 2) < 0) {
        DVDClose(&THPActivePlayer.fileInfo);
        return 0;
      }
      memcpy(&THPActivePlayer.videoInfo, THPWorkBuffer, sizeof(THPActivePlayer.videoInfo));
#ifndef __MWERKS__
      THPActivePlayer.videoInfo.xSize = port_get_be32(&THPWorkBuffer[0]);
      THPActivePlayer.videoInfo.ySize = port_get_be32(&THPWorkBuffer[1]);
      THPActivePlayer.videoInfo.videoType = port_get_be32(&THPWorkBuffer[2]);
#endif
      offset += sizeof(THPActivePlayer.videoInfo);
      break;
    case THP_COMPONENT_AUDIO:
      if (DVDReadPrio(&THPActivePlayer.fileInfo, THPWorkBuffer, 0x20, offset, 2) < 0) {
        DVDClose(&THPActivePlayer.fileInfo);
        return 0;
      }
      memcpy(&THPActivePlayer.audioInfo, THPWorkBuffer, sizeof(THPActivePlayer.audioInfo));
#ifndef __MWERKS__
      THPActivePlayer.audioInfo.sndChannels = port_get_be32(&THPWorkBuffer[0]);
      THPActivePlayer.audioInfo.sndFrequency = port_get_be32(&THPWorkBuffer[1]);
      THPActivePlayer.audioInfo.sndNumSamples = port_get_be32(&THPWorkBuffer[2]);
      THPActivePlayer.audioInfo.sndNumTracks = port_get_be32(&THPWorkBuffer[3]);
#endif
      offset += sizeof(THPActivePlayer.audioInfo);
      THPActivePlayer.audioExist = 1;
      break;
    default:
      return 0;
    }
  }
  THPActivePlayer.internalState = THP_STATE_STOPPED;
  THPActivePlayer.state = THP_STATE_STOPPED;
  THPActivePlayer.playFlag = 0;
  THPActivePlayer.onMemory = onMemory;
  THPActivePlayer.open = 1;
  THPActivePlayer.curVolume = lbl_8037A12C;
  THPActivePlayer.targetVolume = THPActivePlayer.curVolume;
  THPActivePlayer.rampCount = 0;
  return 1;
}
#pragma pop

void THPPlayerQuit(void) {
  s32 level;

  level = OSDisableInterrupts();
  if (THPOldAIDCallback != 0) {
    AIRegisterDMACallback(THPOldAIDCallback);
  }
  OSRestoreInterrupts(level);
  THPInitialized = 0;
}

// audioSystem is 0 when the player has the sound for itself, otherwise it mixes into what another callback plays
s32 THPPlayerInit(s32 audioSystem) {
  s32 level;

  memset(&THPActivePlayer, 0, PORT_OFFSET(THPPlayer, pad1F0));
  OSInitMessageQueue(&THPUsedTextureQueue, lbl_80344980, THP_TEXTURE_SETS);
  if (THPInit() == 0) {
    return 0;
  }
  level = OSDisableInterrupts();
  THPAudioSystem = audioSystem;
  THPSoundBufferIndex = 0;
  THPLastAudioBuffer = 0;
  THPCurAudioBuffer = 0;
  THPOldAIDCallback = AIRegisterDMACallback(THPAudioCallback);
  if (THPOldAIDCallback == NULL && THPAudioSystem != 0) {
    AIRegisterDMACallback(NULL);
    OSRestoreInterrupts(level);
    return 0;
  }
  OSRestoreInterrupts(level);
  if (THPAudioSystem == 0) {
    memset(THPSoundBuffer, 0, sizeof(THPSoundBuffer));
    DCFlushRange(THPSoundBuffer, sizeof(THPSoundBuffer));
    AIInitDMA((uptr)(THPSoundBuffer + THPSoundBufferIndex * THP_SOUND_BUFFER_SIZE), THP_SOUND_BUFFER_SIZE);
    AIStartDMA();
  }
  THPInitialized = 1;
  return 1;
}
#pragma force_active off
