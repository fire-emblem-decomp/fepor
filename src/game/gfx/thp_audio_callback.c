#include "m2c/m2c_prelude.h"
#include "game/gfx/thp_old_audio_callback.h"
#include "game/gfx/thp_sound_buffers.h"
#include "game/gfx/thp_queues.h"
#include "game/proto/gfx_functions.h"
#ifdef PORT_AURORA
#include "game/port_audio.h"
#endif
#ifdef PORT_GAME_SDK
u32 AIGetDMAStartAddr(void);
void AIInitDMA(u32 ADDRESS, u32 SIZE);
void DCFlushRange(void *ADDRESS, u32 SIZE);
void DCInvalidateRange(void *ADDRESS, u32 SIZE);
s32 OSEnableInterrupts(void);
s32 OSRestoreInterrupts(s32 LEVEL);
#endif
extern u8 THPSoundBuffer[2][THP_SOUND_BUFFER_SIZE];

// runs each time the sound output starts a buffer. puts the other one up as the next and fills it.
// when the game's own mixer runs too, its callback comes first and the movie is mixed with the buffer that it has put up
void THPAudioCallback(void) {
  s32 LEVEL;

  if (THPAudioSystem == 0) {
    THPSoundBufferIndex ^= 1;
    AIInitDMA((uptr)THPSoundBuffer[THPSoundBufferIndex], THP_SOUND_BUFFER_SIZE);
    LEVEL = OSEnableInterrupts();
    THPMixAudio((s16 *)THPSoundBuffer[THPSoundBufferIndex], NULL, THP_SOUND_SAMPLES);
    DCFlushRange(THPSoundBuffer[THPSoundBufferIndex], THP_SOUND_BUFFER_SIZE);
    OSRestoreInterrupts(LEVEL);
    return;
  }

  if (THPAudioSystem == 1) {
    if (THPLastAudioBuffer != NULL) {
      THPCurAudioBuffer = THPLastAudioBuffer;
    }
    THPOldAIDCallback();
#ifdef PORT_AURORA
    THPLastAudioBuffer = fepor_ai_dma_buffer();
#else
    THPLastAudioBuffer = (void *)(AIGetDMAStartAddr() + 0x80000000);
#endif
  } else {
    THPOldAIDCallback();
#ifdef PORT_AURORA
    THPCurAudioBuffer = fepor_ai_dma_buffer();
#else
    THPCurAudioBuffer = (void *)(AIGetDMAStartAddr() + 0x80000000);
#endif
  }
  THPSoundBufferIndex ^= 1;
  AIInitDMA((uptr)THPSoundBuffer[THPSoundBufferIndex], THP_SOUND_BUFFER_SIZE);
  LEVEL = OSEnableInterrupts();
  if (THPCurAudioBuffer != NULL) {
    DCInvalidateRange(THPCurAudioBuffer, THP_SOUND_BUFFER_SIZE);
  }
  THPMixAudio((s16 *)THPSoundBuffer[THPSoundBufferIndex], THPCurAudioBuffer, THP_SOUND_SAMPLES);
  DCFlushRange(THPSoundBuffer[THPSoundBufferIndex], THP_SOUND_BUFFER_SIZE);
  OSRestoreInterrupts(LEVEL);
}
