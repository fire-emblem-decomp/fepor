// matching note: a sampleAt helper that only indexes and a local table address copy in one of two identical branches
// it changes no behaviour, plainer code compiles to different instructions
#include "m2c/m2c_prelude.h"
#include "game/gfx/thp_player_record.h"
#include "game/proto/gfx_functions.h"
#pragma force_active off

#ifdef PORT_GAME_SDK
void *memcpy(void *DST, const void *SRC, u32 N);
void *memset(void *DST, s32 C, u32 N);
#endif
// how loud each volume from 0 to 127 is, 0x8000 for all of it
extern u16 THPVolumeTable[];

// a movie's sample pairs are right then left, the order the console's audio dma takes. the host's output takes left first
#ifdef PORT_AURORA
#define MOVIE_FIRST 1
#define MOVIE_SECOND 0
#else
#define MOVIE_FIRST 0
#define MOVIE_SECOND 1
#endif

static inline s16 sampleAt(const s16 *DATA, u32 INDEX) {
  return DATA[INDEX];
}

#pragma push
#pragma opt_dead_assignments off
// MixAudio of the sdk, adds the sound of the movie to SOURCE, or gives it alone when that is NULL. without a movie, or when no sound
// is decoded yet, SOURCE or silence comes out as it is
void THPMixAudio(s16 *DESTINATION, s16 *SOURCE, u32 SAMPLES) {
  u32 N;
  s16 *DST;
  s16 *SRC;
  if (SOURCE != NULL) {
    if (THPActivePlayer.open != 0 && THPActivePlayer.internalState == THP_STATE_PLAYING && THPActivePlayer.audioExist != 0) {
      const u16 *TABLE;
      THPAudioBuffer *B;
      u32 K;
      u32 i;
      s32 G;
      s32 V;
      s32 AUDIO;
      s16 *P;
      s16 INPUT;
      N = SAMPLES;
      DST = DESTINATION;
      SRC = SOURCE;
      for (;;) {
        if (THPActivePlayer.playAudioBuffer == NULL) {
          THPActivePlayer.playAudioBuffer = PopDecodedAudioBuffer(0);
          if (THPActivePlayer.playAudioBuffer == NULL) {
            memcpy(DST, SRC, N * 4);
            return;
          }
          THPActivePlayer.curAudioNumber++;
        }
        B = THPActivePlayer.playAudioBuffer;
        K = B->validSample;
        if (K == 0) {
          continue;
        }
        if (K >= N) {
          K = N;
        }
        P = B->curPtr;
        TABLE = THPVolumeTable;
        for (i = 0; i < K; i++) {
          if (THPActivePlayer.rampCount != 0) {
            THPActivePlayer.rampCount--;
            THPActivePlayer.curVolume += THPActivePlayer.deltaVolume;
          } else {
            THPActivePlayer.curVolume = THPActivePlayer.targetVolume;
          }
          INPUT = SRC[0];
          G = TABLE[(s32)THPActivePlayer.curVolume];
          AUDIO = sampleAt(P, MOVIE_FIRST);
          V = INPUT + ((G * (s16)AUDIO) >> 15);
          if (V < -0x8000) {
            V = -0x8000;
          }
          if (V > 0x7FFF) {
            V = 0x7FFF;
          }
          DST[0] = V;
          AUDIO = sampleAt(P, MOVIE_SECOND);
          INPUT = SRC[1];
          V = INPUT + ((G * (s16)AUDIO) >> 15);
          if (V < -0x8000) {
            V = -0x8000;
          }
          if (V > 0x7FFF) {
            V = 0x7FFF;
          }
          DST[1] = V;
          DST += 2;
          SRC += 2;
          P += 2;
        }
        N -= K;
        THPActivePlayer.playAudioBuffer->validSample -= K;
        THPActivePlayer.playAudioBuffer->curPtr = P;
        if (THPActivePlayer.playAudioBuffer->validSample == 0) {
          PushFreeAudioBuffer(THPActivePlayer.playAudioBuffer);
          THPActivePlayer.playAudioBuffer = NULL;
        }
        if (N == 0) {
          break;
        }
      }
    } else {
      memcpy(DESTINATION, SOURCE, SAMPLES * 4);
    }
  } else {
    if (THPActivePlayer.open != 0 && THPActivePlayer.internalState == THP_STATE_PLAYING && THPActivePlayer.audioExist != 0) {
      THPAudioBuffer *B;
      u32 K;
      u32 i;
      s16 *P;
      s32 G;
      s32 V;
      N = SAMPLES;
      DST = DESTINATION;
      for (;;) {
        if (THPActivePlayer.playAudioBuffer == NULL) {
          THPActivePlayer.playAudioBuffer = PopDecodedAudioBuffer(0);
          if (THPActivePlayer.playAudioBuffer == NULL) {
            memset(DST, 0, N * 4);
            return;
          }
          THPActivePlayer.curAudioNumber++;
        }
        B = THPActivePlayer.playAudioBuffer;
        K = B->validSample;
        if (K == 0) {
          continue;
        }
        if (K >= N) {
          K = N;
        }
        P = B->curPtr;
        for (i = 0; i < K; i++) {
          if (THPActivePlayer.rampCount != 0) {
            THPActivePlayer.rampCount--;
            THPActivePlayer.curVolume += THPActivePlayer.deltaVolume;
          } else {
            THPActivePlayer.curVolume = THPActivePlayer.targetVolume;
          }
          G = THPVolumeTable[(s32)THPActivePlayer.curVolume];
          V = (G * P[MOVIE_FIRST]) >> 15;
          if (V < -0x8000) {
            V = -0x8000;
          }
          if (V > 0x7FFF) {
            V = 0x7FFF;
          }
          DST[0] = V;
          V = (G * P[MOVIE_SECOND]) >> 15;
          if (V < -0x8000) {
            V = -0x8000;
          }
          if (V > 0x7FFF) {
            V = 0x7FFF;
          }
          DST[1] = V;
          DST += 2;
          P += 2;
        }
        N -= K;
        THPActivePlayer.playAudioBuffer->validSample -= K;
        THPActivePlayer.playAudioBuffer->curPtr = P;
        if (THPActivePlayer.playAudioBuffer->validSample == 0) {
          PushFreeAudioBuffer(THPActivePlayer.playAudioBuffer);
          THPActivePlayer.playAudioBuffer = NULL;
        }
        if (N == 0) {
          break;
        }
      }
    } else {
      memset(DESTINATION, 0, SAMPLES * 4);
    }
  }
}
#pragma pop
