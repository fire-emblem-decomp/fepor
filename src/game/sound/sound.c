#include "m2c/m2c_prelude.h"
#ifndef __MWERKS__
#include "game/port_irq_lock.h"
#endif
#ifdef PORT_AURORA
#include "game/port_audio.h"
#endif
#ifdef FEPOR_RUNTIME
#include <stdio.h>
#include "game/port_runtime.h"
#include "musyx/musyx.h"
void sndFXSetFilter(u32 VOICE, SND_FILTER FILTER, u32 FREQUENCY);
#define DVDOpen fepor_dvd_open
#define DVDReadPrio fepor_dvd_read_prio
#endif
#include "game/sound/arq_req.h"
#include "game/sound/snd_mgr.h"
#include "game/proto/system_functions.h"
#include "game/proto/sound_functions.h"
#include "game/proto/file_cache.h"
#include "game/proto/sound.h"
#include "game/proto/arena.h"

// the sound library of the game (sound.c). the sound manager (sound_manager.c) calls it with the number of a stream, a sequence or a
// voice. reads from the disc go through its own little queue of files (disc_file_queue.c), whose callbacks come back here

#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings of the file in the original's order. the function itself is stripped
static void tu_pool_lbl_80277D80(const char **P) {
  P[0] = "sound:dma_length overflow !!\012";
  P[1] = "%s%s";
  P[2] = ".stm";
  P[3] = ".song";
  P[4] = "";
  P[5] = ".slib";
  P[6] = ".stbl";
  P[7] = ".etbl";
  P[8] = "sound.c : POP\211\302\224\134\202\310\203O\203\213\201[\203v\202\252\202\240\202\350\202\334\202\271\202\361\201B\012";
  P[9] = ".pool";
  P[10] = ".proj";
  P[11] = ".sdir";
  P[12] = ".samp";
  P[13] = "_etc.pool";
  P[14] = "_etc.proj";
  P[15] = "_etc.sdir";
  P[16] = "_etc.samp";
  P[17] = "_magic.pool";
  P[18] = "_magic.proj";
  P[19] = "_magic.sdir";
  P[20] = "_magic.samp";
}

#ifdef PORT_GAME_SDK
void *memset(void *, s32, u32);
char *strcpy(char *, const char *);
int sprintf(char *, const char *, ...);
void OSReport(const char *, ...);
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32);
u32 OSGetResetCode(void);
s32 OSCreateThread(void *, void (*)(void), void *, void *, u32, s32, u16);
s32 OSResumeThread(void *);
void OSCancelThread(void *);
void OSYieldThread(void);
void OSSetSaveRegion(void *, void *);
void DCFlushRange(void *, u32);
void DCInvalidateRange(void *, u32);
s32 DVDOpen(char *, void *);
s32 DVDClose(void *);
s32 DVDReadPrio(void *, void *, s32, s32, s32);
typedef struct { u8 data[0x20]; } ARQRequest;
void ARInit(u32 *, u32);
u32 ARAlloc(u32);
u32 ARGetBaseAddress(void);
void ARQInit(void);
void ARQFlushQueue(void);
void ARQPostRequest(void *REQUEST, u32 OWNER, u32 TYPE, u32 PRIORITY, u32 SOURCE, u32 DEST, u32 LENGTH, void (*CALLBACK)(void *));
void AIInit(void *);
s32 AIRegisterDMACallback(void (*)(void));
u32 AIGetDMAStartAddr(void);
u32 AIGetDMALength(void);
#define ARQ_TYPE_MRAM_TO_ARAM 0
#define ARQ_TYPE_ARAM_TO_MRAM 1
#define ARQ_PRIORITY_LOW 0
#endif

// musyx's own types for its four effects. their work areas are opaque to the game
#ifdef FEPOR_RUNTIME
typedef SND_AUX_REVERBHI ReverbHi;
typedef SND_AUX_REVERBSTD ReverbStd;
typedef SND_AUX_CHORUS Chorus;
typedef SND_AUX_DELAY Delay;
#else
typedef struct ReverbHi {
  u8 rv[0x1C4];
  u8 tempDisableFX;
  u8 pad1C5[3];
  f32 coloration;
  f32 mix;
  f32 time;
  f32 damping;
  f32 preDelay;
  f32 crosstalk;
} ReverbHi;

typedef struct ReverbStd {
  u8 rv[0x13C];
  u8 tempDisableFX;
  u8 pad13D[3];
  f32 coloration;
  f32 mix;
  f32 time;
  f32 damping;
  f32 preDelay;
} ReverbStd;

typedef struct Chorus {
  u8 work[0x90];
  u32 baseDelay;
  u32 variation;
  u32 period;
} Chorus;

typedef struct Delay {
  u8 work[0x3C];
  u32 delay[3];
  u32 feedback[3];
  u32 output[3];
} Delay;
#endif

#ifndef FEPOR_RUNTIME
u8 sndIsInstalled(void);
void sndSetHooks(void *);
void sndInit(s32, s32, s32, s32, s32, u32);
void sndOutputMode(s32);
void sndVolume(u8, u8, u8);
void sndAuxCallbackPrepareReverbHI(ReverbHi *);
void sndAuxCallbackPrepareReverbSTD(ReverbStd *);
void sndAuxCallbackPrepareChorus(Chorus *);
void sndAuxCallbackPrepareDelay(Delay *);
void sndAuxCallbackReverbHI(void);
void sndAuxCallbackChorus(void);
void sndSetAuxProcessingCallbacks(s32, void (*)(void), void *, u8, s32, void (*)(void), void *, u8, s32);
void sndSetSampleDataUploadCallback(void *(*)(u32, u32), u32);
#ifdef PORT_AURORA
u8 sndPushGroup(void *, u16, void *, void *, void *);
#else
u8 sndPushGroup(void *, u16, s32, void *, void *);
#endif
void sndPopGroup(void);
u32 sndStreamAllocLength(u32 NUM, u32 FLAGS);
u32 sndStreamAllocEx(u8 PRIORITY, void *BUFFER, u32 SAMPLES, u32 FREQUENCY, u8 VOLUME, u8 PAN, u8 SPAN, u8 AUX_A, u8 AUX_B, u8 STUDIO, u32 FLAGS, u32 (*UPDATE)(void *, u32, void *, u32, u32), u32 USER, void *ADPCM_INFO);
void sndStreamActivate(s32);
void sndStreamFree(s32);
void sndStreamFrq(u32 VOICE, u32 FREQUENCY);
void sndStreamMixParameter(s32, s32, s32, u8, s32);
u32 sndFXStartEx(s32, u8, s32, s32);
s32 sndFXCheck(s32);
void sndFXKeyOff(u32);
void sndFXCtrl(u32, s32, u8);
void sndFXCtrl14(u32, s32, u16);
void sndFXSetFilter(u32, s32, s32);
u8 sndSeqGetValid(u32);
void sndSeqStop(u32);
void sndSeqContinue(s32);
void sndSeqVolume(u8, s32, s32, s32);
void sndSeqMute(s32, s32, s32);
void sndSeqSetMidiCtrl(u32, u8, s32, u8);
#ifdef PORT_AURORA
u32 sndSeqPlayEx(u16, u16, void *, void *, u8);
#else
s32 sndSeqPlayEx(u16, u16, void *, s32, s32);
#endif
// the game's musyx takes these as words, so the volume isn't cut to a byte first
#define FX_CONTROL(VOICE, CONTROL, VALUE) ((*(void (*)(u32, s32, s32))&sndFXCtrl)(VOICE, CONTROL, VALUE))
#else
#define FX_CONTROL(VOICE, CONTROL, VALUE) sndFXCtrl(VOICE, CONTROL, VALUE)
#endif

// the controls of a voice, midi and musyx's own
#ifndef SND_MIDICTRL_VOLUME
#define SND_MIDICTRL_VOLUME 0x07
#define SND_MIDICTRL_PANNING 0x0A
#define SND_MIDICTRL_REVERB 0x5B
#define SND_MIDICTRL_CHORUS 0x5D
#define SND_MIDICTRL_PITCHBEND 0x80
#define SND_MIDICTRL_SPANNING 0x83
#define SND_SEQVOL_PAUSE 2
#endif

#define NO_VOICE 0xFFFFFFFF
#define PAN_LEFT 0
#define PAN_CENTER 0x40
#define PAN_RIGHT 0x7F

// the samples a voice of a stream has at a time
#define STREAM_VOICE_SAMPLES 0xE00
// and the flags for musyx, with samples as they are or as adpcm
#define STREAM_VOICE_PCM 0x10000
#define STREAM_VOICE_ADPCM 0x10001
// in the number a voice gives back to its callback
#define STREAM_VOICE_IS_RIGHT 0x100

// the file of samples that is open
#define SOUND_DVD (&SOUND_MANAGER.DVD)
// how much of it musyx takes at a time
#define SAMPLE_CHUNK 0x20000
#define ARAM_FOR_SAMPLES 0xBFC000

u32 lbl_8031CB98[8];
static ReverbHi lbl_8031CBB8;
static ReverbStd lbl_8031CD98;
static Chorus lbl_8031CEEC;
static Delay lbl_8031CF88;
#ifdef PORT_GAME_SDK
u8 lbl_8031CFE8[0x318];
#else
OSThread lbl_8031CFE8[1];
#endif
static u8 lbl_8031D300[0x4000];
SoundManager SOUND_MANAGER;
// groups of samples that the sound thread has to load, each as its number + 1: those of the second bank, all of that bank that were ever
// asked for, and those of the third
s32 GROUP_QUEUE[16];
u8 GROUPS_WANTED[16];
s32 COMMON_GROUP_QUEUE[16];

extern char lbl_80323AA8[];
// a slow wave for two controllers of all sequences, and its step in a tick
extern s16 lbl_803750D8;
extern s16 lbl_80375AB8;
// the size of the samples of the common bank, which stay in memory over a reset
extern s32 lbl_80375ABC;
extern volatile u8 lbl_80375AC0;
extern s32 lbl_80375AC4;

#define STACK_SIZE 0x4000

// mwcc lays out .bss in first-use order. the linker strips this
static void keep_order(void) {
  void *volatile POINTER;
  POINTER = &lbl_8031CB98;
  POINTER = &lbl_8031CBB8;
  POINTER = &lbl_8031CD98;
  POINTER = &lbl_8031CEEC;
  POINTER = &lbl_8031CF88;
  POINTER = &lbl_8031CFE8;
  POINTER = &lbl_8031D300;
  POINTER = &SOUND_MANAGER;
  POINTER = &GROUP_QUEUE;
  POINTER = &GROUPS_WANTED;
  POINTER = &COMMON_GROUP_QUEUE;
}

// memory for musyx comes from the heap of the game
static inline void init_hardware(void) {
#ifdef FEPOR_RUNTIME
  extern void SndFree(void *BLOCK);
  extern void *SndAlloc(size_t SIZE);
  SND_HOOKS HOOKS = {SndAlloc, SndFree};
#else
  extern void SndFree();
  extern void SndAlloc(void *SIZE);
  void (*HOOKS[2])(void) = {(void (*)())SndAlloc, SndFree};
#endif
  ARInit(lbl_8031CB98, 8);
  ARQInit();
  AIInit(NULL);
  ARAlloc(ARAM_FOR_SAMPLES);
#ifdef FEPOR_RUNTIME
  sndSetHooks(&HOOKS);
#else
  sndSetHooks(HOOKS);
#endif
}

// the pool entry of the hooks has to come first in .sdata2. the linker strips this
static void keep_hooks_first(void) {
  init_hardware();
}

static inline void lock(void) {
#ifndef __MWERKS__
  port_irq_lock();
#else
  if (SOUND_MANAGER.LOCKS == 0) {
    SOUND_MANAGER.LOCK_LEVEL = OSDisableInterrupts();
  }
  SOUND_MANAGER.LOCKS++;
#endif
}

static inline void unlock(void) {
#ifndef __MWERKS__
  port_irq_unlock();
#else
  if (SOUND_MANAGER.LOCKS != 0) {
    if (--SOUND_MANAGER.LOCKS == 0) {
      OSRestoreInterrupts(SOUND_MANAGER.LOCK_LEVEL);
    }
  }
#endif
}

// a stereo stream is two voices at the far left and right. off the middle one of them gets quieter
static inline void set_pan(s32 INDEX, u8 PAN) {
  StreamChannel *STREAM;
  f32 RIGHT;
  f32 LEFT;

  STREAM = &SOUND_MANAGER.STREAM[INDEX];
  if (STREAM->FLAGS == 0) return;
  STREAM->PAN = PAN;
  if (!(STREAM->FLAGS & STREAM_PLAYS)) return;
  if (STREAM->SIDES == STREAM_MONO) {
    sndStreamMixParameter(STREAM->SIDE[0].VOICE, STREAM->VOLUME, PAN, STREAM->REVERB, 0);
    return;
  }
  LEFT = STREAM->VOLUME;
  RIGHT = LEFT;
  if (PAN < PAN_CENTER) {
    RIGHT = PAN * LEFT / 63.0f;
  }
  if (!(PAN - PAN_CENTER < 0)) {
    LEFT = (PAN_RIGHT - PAN) * LEFT / 63.0f;
  }
  sndStreamMixParameter(STREAM->SIDE[0].VOICE, LEFT, PAN_LEFT, STREAM->REVERB, 0);
  sndStreamMixParameter(STREAM->SIDE[1].VOICE, RIGHT, PAN_RIGHT, STREAM->REVERB, 0);
}

// ends a stream. one that doesn't play yet ends as soon as it would
static inline void stop_stream(StreamChannel *STREAM) {
  if (STREAM->FLAGS == 0) {
    return;
  }
  if (!(STREAM->FLAGS & STREAM_PLAYS)) {
    STREAM->FLAGS |= STREAM_STOPS;
    return;
  }
  if (STREAM->FLAGS & STREAM_IN_ARAM) {
    SOUND_MANAGER.ARAM_PART_USED[STREAM->ARAM_PART] = 0;
  }
  STREAM->FLAGS = 0;
  lock();
  DiscFileClose(STREAM->SIDE[0].FILE);
  DiscFileClose(STREAM->SIDE[1].FILE);
  sndStreamFree(STREAM->SIDE[0].VOICE);
  if (STREAM->SIDES == STREAM_STEREO) {
    sndStreamFree(STREAM->SIDE[1].VOICE);
  }
  unlock();
  SOUND_MANAGER.LAST_STREAM = -1;
}

#pragma push
#pragma use_lmw_stmw on
// the two inlines above for SndStreamsTick, which shares its variables with them
#define SET_PAN(INDEX, VALUE) do { \
  u8 PAN = (VALUE); \
  STREAM = &SOUND_MANAGER.STREAM[(u32)(INDEX)]; \
  if (STREAM->FLAGS != 0) { \
    STREAM->PAN = PAN; \
    if (STREAM->FLAGS & STREAM_PLAYS) { \
      if (STREAM->SIDES == STREAM_MONO) { \
        sndStreamMixParameter(STREAM->SIDE[0].VOICE, STREAM->VOLUME, PAN, STREAM->REVERB, 0); \
      } else { \
        LEFT = STREAM->VOLUME; \
        RIGHT = LEFT; \
        if (PAN < PAN_CENTER) { \
          RIGHT = PAN * LEFT / 63.0f; \
        } \
        if (!(PAN - PAN_CENTER < 0)) { \
          LEFT = (PAN_RIGHT - PAN) * LEFT / 63.0f; \
        } \
        sndStreamMixParameter(STREAM->SIDE[0].VOICE, LEFT, PAN_LEFT, STREAM->REVERB, 0); \
        sndStreamMixParameter(STREAM->SIDE[1].VOICE, RIGHT, PAN_RIGHT, STREAM->REVERB, 0); \
      } \
    } \
  } \
} while (0)

#define STOP_STREAM(INDEX) do { \
  STREAM = &SOUND_MANAGER.STREAM[(u32)(INDEX)]; \
  if (STREAM->FLAGS != 0) { \
    if (!(STREAM->FLAGS & STREAM_PLAYS)) { \
      STREAM->FLAGS |= STREAM_STOPS; \
    } else { \
      if (STREAM->FLAGS & STREAM_IN_ARAM) { \
        SOUND_MANAGER.ARAM_PART_USED[STREAM->ARAM_PART] = 0; \
      } \
      STREAM->FLAGS = 0; \
      lock(); \
      DiscFileClose(STREAM->SIDE[0].FILE); \
      DiscFileClose(STREAM->SIDE[1].FILE); \
      sndStreamFree(STREAM->SIDE[0].VOICE); \
      if (STREAM->SIDES == STREAM_STEREO) { \
        sndStreamFree(STREAM->SIDE[1].VOICE); \
      } \
      unlock(); \
      SOUND_MANAGER.LAST_STREAM = -1; \
    } \
  } \
} while (0)

#pragma force_active on
// a tick of the streams: their fades, and the end of those that have stopped
void SndStreamsTick(void) {
  StreamChannel *STREAM;
  f32 RIGHT;
  f32 LEFT;
  s32 i;
  StreamChannel *FADING;

  for (i = 0; i < STREAMS; i++) {
    FADING = &SOUND_MANAGER.STREAM[i];
    if (!(FADING->FLAGS & STREAM_PLAYS) || (FADING->FLAGS & STREAM_PAUSED)) continue;
    if (FADING->FLAGS & STREAM_STOPS) {
      FADING->FLAGS &= ~STREAM_STOPS;
      STOP_STREAM(i);
      continue;
    }
    if (FADING->FLAGS & STREAM_FADES_TO_PAUSE) {
      if (FADING->VOLUME == FADING->FADE_TO) {
        if (0.0f == FADING->VOLUME) {
          FADING->FLAGS |= STREAM_PAUSED;
        }
        FADING->FLAGS &= ~STREAM_FADES_TO_PAUSE;
        continue;
      }
      FADING->VOLUME = FADING->VOLUME - FADING->FADE_STEP;
      if (FADING->VOLUME <= FADING->FADE_TO) {
        FADING->VOLUME = FADING->FADE_TO;
      }
      SET_PAN(i, FADING->PAN);
    }
    if (FADING->FLAGS & STREAM_FADES_OUT) {
      if (0.0f == FADING->VOLUME) {
        FADING->FLAGS &= ~STREAM_FADES_OUT;
        STOP_STREAM(i);
        continue;
      }
      FADING->VOLUME -= FADING->FADE_STEP;
      if (FADING->VOLUME <= 0.0f) {
        FADING->VOLUME = 0.0f;
      }
      SET_PAN(i, FADING->PAN);
    }
    if (FADING->FLAGS & STREAM_FADES_IN) {
      FADING->VOLUME = FADING->VOLUME + FADING->FADE_STEP;
      if (FADING->VOLUME >= FADING->FULL_VOLUME) {
        FADING->VOLUME = FADING->FULL_VOLUME;
        FADING->FADE_STEP = 0.0f;
        FADING->FLAGS &= ~STREAM_FADES_IN;
      }
      SET_PAN(i, FADING->PAN);
    }
  }
}
#pragma pop

#pragma push
#pragma force_active on
// the flags of a stream, 0 for one that is free
u16 SndStreamGetFlags(s32 INDEX) {
  return SOUND_MANAGER.STREAM[INDEX].FLAGS;
}

void SndStreamSetRate(s32 INDEX, u16 FREQUENCY) {
  StreamChannel *STREAM;
  STREAM = &SOUND_MANAGER.STREAM[INDEX];
  if (STREAM->FLAGS) {
    STREAM->FREQUENCY = FREQUENCY;
    if (STREAM->FLAGS & STREAM_PLAYS) {
      lock();
      sndStreamFrq(STREAM->SIDE[0].VOICE, STREAM->FREQUENCY);
      if (STREAM->SIDES == STREAM_STEREO) {
        sndStreamFrq(STREAM->SIDE[1].VOICE, STREAM->FREQUENCY);
      }
      unlock();
    }
  }
}

// these two only store their value, the pan sets everything again
void SndStreamSetReverb(s32 INDEX, s32 REVERB) {
  StreamChannel *STREAM;

  STREAM = &SOUND_MANAGER.STREAM[INDEX];
  if (STREAM->FLAGS == 0) return;
  STREAM->REVERB = (u8)REVERB;
  if (!(STREAM->FLAGS & STREAM_PLAYS)) return;
  set_pan(INDEX, STREAM->PAN);
}

void SndStreamSetVolume(s32 INDEX, u8 VOLUME) {
  StreamChannel *STREAM;

  STREAM = &SOUND_MANAGER.STREAM[INDEX];
  if (STREAM->FLAGS == 0) return;
  STREAM->FULL_VOLUME = STREAM->VOLUME = VOLUME;
  if (!(STREAM->FLAGS & STREAM_PLAYS)) return;
  set_pan(INDEX, STREAM->PAN);
}

void SndStreamSetPan(s32 INDEX, s32 PAN) {
  StreamChannel *STREAM;
  f32 RIGHT;
  f32 LEFT;

  STREAM = &SOUND_MANAGER.STREAM[INDEX];
  if (STREAM->FLAGS == 0) return;
  STREAM->PAN = (u8)PAN;
  if (!(STREAM->FLAGS & STREAM_PLAYS)) return;
  if (STREAM->SIDES == STREAM_MONO) {
    sndStreamMixParameter(STREAM->SIDE[0].VOICE, STREAM->VOLUME, PAN, STREAM->REVERB, 0);
    return;
  }
  LEFT = STREAM->VOLUME;
  RIGHT = LEFT;
  if ((u8)PAN < PAN_CENTER) {
    RIGHT = (u8)PAN * LEFT / 63.0f;
  }
  if (!((u8)PAN - PAN_CENTER < 0)) {
    LEFT = (PAN_RIGHT - (u8)PAN) * LEFT / 63.0f;
  }
  sndStreamMixParameter(STREAM->SIDE[0].VOICE, LEFT, PAN_LEFT, STREAM->REVERB, 0);
  sndStreamMixParameter(STREAM->SIDE[1].VOICE, RIGHT, PAN_RIGHT, STREAM->REVERB, 0);
}

// the times are in milliseconds, a tick has 16.7
#define MS_PER_TICK 16.666666f

// a paused stream goes on and fades in
void SndStreamResume(s32 INDEX) {
  f32 TICKS;
  s32 TIME;
  StreamChannel *STREAM;

  STREAM = &SOUND_MANAGER.STREAM[INDEX];
  TIME = SOUND_MANAGER.RESUME_TIME;
  if (STREAM->FLAGS != 0) {
    TICKS = TIME / MS_PER_TICK;
    if (TICKS < 1.0f) {
      TICKS = 1.0f;
    }
    STREAM->FLAGS &= ~STREAM_PAUSED;
    STREAM->FADE_STEP = (STREAM->FULL_VOLUME - STREAM->VOLUME) / TICKS;
    STREAM->FLAGS |= STREAM_FADES_IN;
    STREAM->FLAGS &= ~STREAM_FADES_OUT;
    STREAM->FLAGS &= ~STREAM_FADES_TO_PAUSE;
  }
}

// a stream fades out and pauses
void SndStreamPause(s32 INDEX) {
  s32 TIME;
  StreamChannel *STREAM;
  f32 TICKS;
  s32 TARGET;
  f32 VOLUME;
  f32 PERCENT = 0.0f;

  STREAM = &SOUND_MANAGER.STREAM[INDEX];
  TIME = SOUND_MANAGER.PAUSE_TIME;
  if (STREAM->FLAGS != 0) {
    TICKS = (f32)TIME / MS_PER_TICK;
    if (TICKS < 1.0f) {
      TICKS = 1.0f;
    }
    TARGET = (s32)((STREAM->FULL_VOLUME * PERCENT) / 100.0f);
    VOLUME = STREAM->VOLUME;
    if ((f32)TARGET > VOLUME) {
      TARGET = (s32)VOLUME;
    }
    STREAM->FADE_TO = (f32)TARGET;
    STREAM->FADE_STEP = (STREAM->VOLUME - STREAM->FADE_TO) / TICKS;
    STREAM->FLAGS |= STREAM_FADES_TO_PAUSE;
    STREAM->FLAGS &= ~STREAM_FADES_IN;
    STREAM->FLAGS &= ~STREAM_FADES_OUT;
  }
}

void SndStreamStop(s32 INDEX) {
  StreamChannel *STREAM;

  STREAM = &SOUND_MANAGER.STREAM[INDEX];
  stop_stream(STREAM);
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on

#ifdef PORT_AURORA
static u32 update_stream(void *FIRST, u32 FIRST_COUNT, void *SECOND, u32 SECOND_COUNT, u32 USER) {
  extern u32 SndStreamUpdate(s16 *, u32, s16 *, u32, u32);
  return SndStreamUpdate(FIRST, FIRST_COUNT, SECOND, SECOND_COUNT, USER);
}
#define SOUND_STREAM_CALLBACK update_stream
#else
#define SOUND_STREAM_CALLBACK (u32 (*)(void *, u32, void *, u32, u32))SndStreamUpdate
#endif

#ifdef FEPOR_RUNTIME
#define STREAM_COEFFICIENTS(SIDE) ((SIDE)->ADPCM.coefTab)
#else
#define STREAM_COEFFICIENTS(SIDE) ((SIDE)->ADPCM)
#endif

// whether a side reads this file
#ifdef PORT_AURORA
#define READS_FILE(SIDE, FILE_INFO) ((SIDE)->FILE && &(SIDE)->FILE->fi == (FILE_INFO))
#else
#define READS_FILE(SIDE, FILE_INFO) ((uptr)&(SIDE)->FILE->fi == (FILE_INFO))
#endif

// reads the next piece of a side into the buffer that doesn't play. the right side lies behind the left one in the file. a piece is a
// whole buffer, but near the end the last ones share what is left, so that none gets too short
static inline void read_first_left(StreamChannel *STREAM, s32 WHICH) {
  s32 RIGHT_AT;
  s32 READING;
  s32 LENGTH;
  StreamSide *SIDE;
  u32 SIZE;
  s32 READ_AT;
  unsigned int i;

  STREAM->SIDE[WHICH].PLAYS = 1;
  SIDE = &STREAM->SIDE[WHICH];
  READ_AT = SIDE->READ_AT;
  SIZE = SIDE->SIZE;
  RIGHT_AT = 0;
  if (WHICH != 0) {
    RIGHT_AT = SIZE + (0x20 - (SIZE & 0x1F));
  }
  READING = STREAM_BUFFER_SIZE;
  if (READ_AT + STREAM_BUFFER_SIZE > SIZE) {
    READING = SIZE - READ_AT;
  } else {
    for (i = 2; i < 6; i++) {
      if (READ_AT + i * (unsigned int)STREAM_BUFFER_SIZE > SIZE) {
        READING -= (STREAM_BUFFER_SIZE - (SIZE - (READ_AT + (i - 1) * STREAM_BUFFER_SIZE))) / i;
        READING += 0x20 - (READING & 0x1F);
        break;
      }
    }
  }
  LENGTH = (READING + 0x1F) & ~0x1F;
  if (!(STREAM->FLAGS & STREAM_IN_ARAM)) {
    DiscFileRead(SIDE->FILE, SIDE->BUFFERS[1 - SIDE->PLAYS], LENGTH, STREAM->DATA_AT + READ_AT + RIGHT_AT, SndStreamPieceRead);
  } else {
    s32 SOURCE = READ_AT + RIGHT_AT;
    SOURCE += SOUND_MANAGER.ARAM_PARTS[STREAM->ARAM_PART];
    SOURCE = STREAM->DATA_AT + SOURCE;
    DCInvalidateRange(SIDE->BUFFERS[1 - SIDE->PLAYS], STREAM_BUFFER_SIZE);
#ifdef PORT_AURORA
    SIDE->READING = READING;
    stream_read_aram(SIDE->REQUEST, SOURCE, SIDE->BUFFERS[1 - SIDE->PLAYS], LENGTH, SIDE->FILE);
#else
    ARQPostRequest(SIDE->REQUEST, (u32)SIDE, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW, SOURCE, (u32)SIDE->BUFFERS[1 - SIDE->PLAYS], LENGTH, SndStreamCopied);
#endif
  }
  SIDE->READING = READING;
}

// the same with another order of the variables, which the original's code needs for the right side
static inline void read_first_right(StreamChannel *STREAM, s32 WHICH) {
  StreamSide *SIDE;
  s32 RIGHT_AT;
  s32 READING;
  s32 LENGTH;
  u32 SIZE;
  s32 READ_AT;
  unsigned int i;

  STREAM->SIDE[WHICH].PLAYS = 1;
  SIDE = &STREAM->SIDE[WHICH];
  READ_AT = SIDE->READ_AT;
  SIZE = SIDE->SIZE;
  RIGHT_AT = 0;
  if (WHICH != 0) {
    RIGHT_AT = SIZE + (0x20 - (SIZE & 0x1F));
  }
  READING = STREAM_BUFFER_SIZE;
  if (READ_AT + STREAM_BUFFER_SIZE > SIZE) {
    READING = SIZE - READ_AT;
  } else {
    for (i = 2; i < 6; i++) {
      if (READ_AT + i * (unsigned int)STREAM_BUFFER_SIZE > SIZE) {
        READING -= (STREAM_BUFFER_SIZE - (SIZE - (READ_AT + (i - 1) * STREAM_BUFFER_SIZE))) / i;
        READING += 0x20 - (READING & 0x1F);
        break;
      }
    }
  }
  LENGTH = (READING + 0x1F) & ~0x1F;
  if (!(STREAM->FLAGS & STREAM_IN_ARAM)) {
    DiscFileRead(SIDE->FILE, SIDE->BUFFERS[1 - SIDE->PLAYS], LENGTH, STREAM->DATA_AT + READ_AT + RIGHT_AT, SndStreamPieceRead);
  } else {
    s32 SOURCE = STREAM->DATA_AT + READ_AT + RIGHT_AT + SOUND_MANAGER.ARAM_PARTS[STREAM->ARAM_PART];
    DCInvalidateRange(SIDE->BUFFERS[1 - SIDE->PLAYS], STREAM_BUFFER_SIZE);
#ifdef PORT_AURORA
    SIDE->READING = READING;
    stream_read_aram(SIDE->REQUEST, SOURCE, SIDE->BUFFERS[1 - SIDE->PLAYS], LENGTH, SIDE->FILE);
#else
    ARQPostRequest(SIDE->REQUEST, (u32)SIDE, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW, SOURCE, (u32)SIDE->BUFFERS[1 - SIDE->PLAYS], LENGTH, SndStreamCopied);
#endif
  }
  SIDE->READING = READING;
}

static inline void clear_bytes(u8 *BYTES, u32 COUNT) {
  while (COUNT != 0) { *BYTES++ = 0; COUNT--; }
}

#pragma opt_lifetimes off
#pragma force_active on
// the head of a stream was read: sets the stream up by it, makes the voices and reads the first piece of each side. musyx starts to
// play once those are there (SndStreamPieceRead)
void SndStreamHeadRead(s32 RESULT, DVDFileInfo *FILE_INFO) {
  extern u32 SndStreamUpdate(s16 *FIRST, u32 FIRST_COUNT, s16 *SECOND, u32 SECOND_COUNT, u32 USER);
  StreamChannel *STREAM;
  SndFileHead800B0468 *HEAD;
  s32 READ_AT;
  s32 READING;
  u32 FILE_SIZE;
  u32 INDEX;
  u32 RING_SIZE;
  u8 KIND;
  u8 PAN;

  if (RESULT >= 0) {
    for (INDEX = 0; INDEX < STREAMS; INDEX++) {
      STREAM = &SOUND_MANAGER.STREAM[INDEX];
      if (STREAM->FLAGS != 0 && &STREAM->SIDE[0].FILE->fi == FILE_INFO) break;
    }
    HEAD = STREAM->SIDE[0].HEAD;
    KIND = HEAD->KIND;
    STREAM->FREQUENCY = PORT_RD16(u16, HEAD->FREQUENCY);
    STREAM->SIDES = (u16)PORT_RD32(s32, HEAD->SIDES);
    STREAM->END = PORT_RD32(u32, HEAD->END);
    STREAM->LOOP = PORT_RD32(s32, HEAD->LOOP);
    STREAM->SIDE[0].SIZE = PORT_RD32(u32, HEAD->LEFT_SIZE);
    STREAM->SIDE[1].SIZE = PORT_RD32(u32, HEAD->RIGHT_SIZE);
    STREAM->SIDE[0].LOOP = PORT_RD32(s32, HEAD->LEFT_LOOP);
    STREAM->SIDE[1].LOOP = PORT_RD32(s32, HEAD->RIGHT_LOOP);
    if (STREAM->LOOP != -1U) {
      STREAM->FLAGS |= STREAM_LOOPS;
    } else {
      STREAM->LOOP = 0;
    }
    switch ((s32)KIND) {
    case STREAM_FILE_1:
      break;
    case STREAM_FILE_PCM:
      STREAM->SIDE[0].SIZE = STREAM->END;
      STREAM->SIDE[1].SIZE = STREAM->END;
      STREAM->SIDE[0].LOOP = STREAM->LOOP;
      STREAM->SIDE[1].LOOP = STREAM->LOOP;
      STREAM->DATA_AT = 0x40;
      break;
    case STREAM_FILE_ADPCM:
      STREAM->FLAGS |= STREAM_ADPCM;
#ifdef PORT_AURORA
      for (u32 i = 0; i < 8; i++) {
        for (u32 j = 0; j < 2; j++) {
          STREAM_COEFFICIENTS(&STREAM->SIDE[0])[i][j] = (s16)port_get_be16(HEAD->LEFT_ADPCM + i * 4 + j * 2);
          if (STREAM->SIDES == STREAM_STEREO) {
            STREAM_COEFFICIENTS(&STREAM->SIDE[1])[i][j] = (s16)port_get_be16(HEAD->RIGHT_ADPCM + i * 4 + j * 2);
          }
        }
      }
#else
      MemCopyWords2(STREAM->SIDE[0].ADPCM, HEAD->LEFT_ADPCM, 0x20U);
      if ((u16)STREAM->SIDES == STREAM_STEREO) {
        MemCopyWords2(STREAM->SIDE[1].ADPCM, HEAD->RIGHT_ADPCM, 0x20U);
      }
#endif
      STREAM->DATA_AT = 0x100;
      break;
    }
    STREAM->SIDE[0].PLAYS = 0;
    STREAM->SIDE[0].PLACE = 0;
    STREAM->SIDE[0].READ_AT = 0;
    STREAM->SIDE[0].PLAYED = 0;
    STREAM->SIDE[0].READY[0] = 0;
    STREAM->SIDE[0].READY[1] = 0;
    STREAM->SIDE[0].READY[2] = 0;
    STREAM->SIDE[0].READY[3] = 0;
    STREAM->SIDE[0].READY[4] = 0;
    STREAM->SIDE[1].PLAYS = 0;
    STREAM->SIDE[1].PLACE = 0;
    STREAM->SIDE[1].READ_AT = 0;
    STREAM->SIDE[1].PLAYED = 0;
    STREAM->SIDE[1].READY[0] = 0;
    STREAM->SIDE[1].READY[1] = 0;
    STREAM->SIDE[1].READY[2] = 0;
    STREAM->SIDE[1].READY[3] = 0;
    STREAM->SIDE[1].READY[4] = 0;
    if (!(STREAM->FLAGS & STREAM_IN_ARAM)) {
      read_first_left(STREAM, 0);
      STREAM->FLAGS |= STREAM_READS_LEFT;
      if (STREAM->SIDES == STREAM_STEREO) {
        read_first_right(STREAM, 1);
        STREAM->FLAGS |= STREAM_READS_RIGHT;
      }
    }

    // the head is no longer needed, its buffer is the one musyx plays from
    RING_SIZE = sndStreamAllocLength(STREAM_VOICE_SAMPLES, 0U);
    clear_bytes(STREAM->SIDE[0].RING, RING_SIZE);
    if (STREAM->SIDES == STREAM_STEREO) clear_bytes(STREAM->SIDE[1].RING, RING_SIZE);
    PAN = PAN_LEFT;
    if ((u16)STREAM->SIDES == STREAM_MONO) {
      PAN = PAN_CENTER;
    }
    if (!(STREAM->FLAGS & STREAM_ADPCM)) {
      STREAM->SIDE[0].VOICE = sndStreamAllocEx(255, STREAM->SIDE[0].RING, STREAM_VOICE_SAMPLES, STREAM->FREQUENCY, 0, PAN, 0, 0, 0, 0, STREAM_VOICE_PCM,
        SOUND_STREAM_CALLBACK, INDEX, NULL);
      if ((u16)STREAM->SIDES == STREAM_STEREO) {
        STREAM->SIDE[1].VOICE = sndStreamAllocEx(255, STREAM->SIDE[1].RING, STREAM_VOICE_SAMPLES, STREAM->FREQUENCY, 0, PAN_RIGHT, 0, 0, 0, 0, STREAM_VOICE_PCM,
        SOUND_STREAM_CALLBACK, INDEX | STREAM_VOICE_IS_RIGHT, NULL);
      }
      STREAM->FLAGS |= STREAM_PLAYS;
    } else {
      STREAM->SIDE[0].VOICE = sndStreamAllocEx(255, STREAM->SIDE[0].RING, STREAM_VOICE_SAMPLES, STREAM->FREQUENCY, 0, PAN, 0, 0, 0, 0, STREAM_VOICE_ADPCM,
        SOUND_STREAM_CALLBACK, INDEX, &STREAM->SIDE[0].ADPCM);
      if ((u16)STREAM->SIDES == STREAM_STEREO) {
        STREAM->SIDE[1].VOICE = sndStreamAllocEx(255, STREAM->SIDE[1].RING, STREAM_VOICE_SAMPLES, STREAM->FREQUENCY, 0, PAN_RIGHT, 0, 0, 0, 0, STREAM_VOICE_ADPCM,
        SOUND_STREAM_CALLBACK, INDEX | STREAM_VOICE_IS_RIGHT, &STREAM->SIDE[1].ADPCM);
      }
    }
    set_pan(INDEX, STREAM->PAN);
    STREAM->FADE_STEP = STREAM->FULL_VOLUME;
    STREAM->FLAGS |= STREAM_FADES_IN;
    if (STREAM->FLAGS & STREAM_IN_ARAM) {
      FILE_SIZE = DiscFileGetLength(STREAM->SIDE[0].FILE);
      READ_AT = STREAM->SIDE[0].READ_AT;
      READING = ((u32)(READ_AT + STREAM_BUFFER_SIZE) >= FILE_SIZE) ? FILE_SIZE - READ_AT : STREAM_BUFFER_SIZE;
      DiscFileRead(STREAM->SIDE[0].FILE, STREAM->SIDE[0].BUFFERS[0], (READING + 0x1F) & 0xFFFFFFE0, READ_AT, SndStreamPreloadRead);
      STREAM->SIDE[0].READING = READING;
    }
  }
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
static inline char *stream_path(sptr NAME) {
  sprintf(lbl_80323AA8, "%s%s", NAME, ".stm");
  return lbl_80323AA8;
}

#pragma force_active on
// starts a stream, NAME is its path without the .stm. it is read twice at the same time, once for each side. INTO_ARAM is never set
void SndStreamStartFrom(sptr INDEX, sptr NAME, s32 INTO_ARAM) {
  StreamChannel *STREAM;
  s32 i;
  char *PATH;

  STREAM = &SOUND_MANAGER.STREAM[INDEX];
  if (STREAM->FLAGS != 0) {
    stop_stream(STREAM);
  }
  if (INTO_ARAM != 0) {
    for (i = 0; i < SOUND_MANAGER.ARAM_PART_COUNT; i++) {
      if (SOUND_MANAGER.ARAM_PART_USED[i] == 0) {
        SOUND_MANAGER.ARAM_PART_USED[i] = 1;
        STREAM->ARAM_PART = i;
        break;
      }
    }
    if (i >= SOUND_MANAGER.ARAM_PART_COUNT) {
      return;
    }
  }
  SOUND_MANAGER.LAST_STREAM = INDEX;
#ifdef PORT_AURORA
  for (i = 0; i < 2; i++) {
    STREAM->SIDE[i].READ_AT = 0;
    STREAM->SIDE[i].PLAYED = 0;
    STREAM->SIDE[i].PLACE = 0;
    STREAM->SIDE[i].PLAYS = 0;
    memset(STREAM->SIDE[i].READY, 0, sizeof(STREAM->SIDE[i].READY));
  }
#else
  STREAM->SIDE[0].PLAYS = 0;
  STREAM->SIDE[0].PLACE = 0;
  STREAM->SIDE[0].READ_AT = 0;
  STREAM->SIDE[0].PLAYED = 0;
  STREAM->SIDE[0].READY[0] = 0;
  STREAM->SIDE[0].READY[1] = 0;
  STREAM->SIDE[0].READY[2] = 0;
  STREAM->SIDE[0].READY[3] = 0;
  STREAM->SIDE[0].READY[4] = 0;
  STREAM->SIDE[1].PLAYS = 0;
  STREAM->SIDE[1].PLACE = 0;
  STREAM->SIDE[1].READ_AT = 0;
  STREAM->SIDE[1].PLAYED = 0;
  STREAM->SIDE[1].READY[0] = 0;
  STREAM->SIDE[1].READY[1] = 0;
  STREAM->SIDE[1].READY[2] = 0;
  STREAM->SIDE[1].READY[3] = 0;
  STREAM->SIDE[1].READY[4] = 0;
#endif
  STREAM->PAN = PAN_CENTER;
  STREAM->REVERB = 0;
  STREAM->VOLUME = 0.0f;
  STREAM->FULL_VOLUME = 127.0f;
  STREAM->FADE_TO = 127.0f;
  STREAM->FLAGS = STREAM_USED;
  if (INTO_ARAM != 0) {
    STREAM->FLAGS |= STREAM_IN_ARAM;
  }
  PATH = stream_path(NAME);
  if ((STREAM->SIDE[0].FILE = DiscFileOpen(PATH, 0, 0)) == NULL) {
    STREAM->FLAGS = 0;
    return;
  }
  if ((STREAM->SIDE[1].FILE = DiscFileOpen(PATH, 0, 0)) == NULL) {
    STREAM->FLAGS = 0;
    return;
  }
  DiscFileRead(STREAM->SIDE[0].FILE, STREAM->SIDE[0].RING, 0x100, 0, SndStreamHeadRead);
}

void SndStreamStart(void *INDEX, void *NAME) {
  SndStreamStartFrom((sptr)INDEX, (sptr)NAME, 0);
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
static inline void clear_samples(s16 *SAMPLES, s32 BYTES) { BYTES /= 2; while (BYTES != 0) { *SAMPLES++ = 0; BYTES--; } }

// what happens at the end of a buffer and of the whole stream, in the loops of SndStreamUpdate. FROM is where they copy from
#define GO_ON_AT_END(FROM) \
  if (SIDE->PLACE >= SIDE->LENGTHS[SIDE->PLAYS]) { \
    if (SIDE->READY[0] == 0 && !(STREAM->FLAGS & STREAM_AT_END)) { \
      SIDE->PLAYED -= SIDE->PLACE; \
      SIDE->PLACE = 0; \
      FROM = SIDE->BUFFERS[SIDE->PLAYS]; \
      continue; \
    } \
    SIDE->READY[0] = 0; \
    SIDE->PLACE = 0; \
    SIDE->PLAYS = 1 - SIDE->PLAYS; \
    FROM = SIDE->BUFFERS[SIDE->PLAYS]; \
  } \
  if (SIDE->PLAYED >= STREAM->END) { \
    SIDE->PLAYED = STREAM->LOOP; \
    if (!(STREAM->FLAGS & STREAM_LOOPS)) { \
      STREAM->FLAGS |= STREAM_STOPS; \
      break; \
    } \
  }

#pragma force_active on
// musyx asks for more samples of a side. it can want them in two pieces, since its buffer is a ring. they come from the buffer that
// plays, at whose end the other one follows if it is full, or else the same piece once more. adpcm comes in frames of 8 bytes with 14
// samples
u32 SndStreamUpdate(s16 *FIRST, u32 FIRST_COUNT, s16 *SECOND, u32 SECOND_COUNT, u32 USER) {
  u32 i;
  u8 *BYTES;
  s16 *SAMPLES;
  u8 *TO;
  u16 FLAGS;
  StreamChannel *STREAM;
  StreamSide *SIDE;

  STREAM = &SOUND_MANAGER.STREAM[(u8)USER];
  if (FIRST == NULL && SECOND == NULL && FIRST_COUNT == 0 && SECOND_COUNT == 0) {
    return 0;
  }
  STREAM->SAMPLES_GIVEN = 0;
  FLAGS = STREAM->FLAGS;
  if ((FLAGS & (0x8000 | STREAM_STOPS | STREAM_PAUSED)) || SOUND_MANAGER.MUTED != SOUND_PLAYS) {
    if (!(FLAGS & STREAM_ADPCM)) {
      for (; FIRST_COUNT != 0; FIRST_COUNT--) {
        *FIRST++ = 0;
        STREAM->SAMPLES_GIVEN++;
      }
      for (; SECOND_COUNT != 0; SECOND_COUNT--) {
        *SECOND++ = 0;
        STREAM->SAMPLES_GIVEN++;
      }
      return STREAM->SAMPLES_GIVEN;
    }
    clear_samples(FIRST, FIRST_COUNT / 14 * 8);
    clear_samples(SECOND, SECOND_COUNT / 14 * 8);
    return FIRST_COUNT + SECOND_COUNT;
  }
  if (USER & STREAM_VOICE_IS_RIGHT) {
    SIDE = &STREAM->SIDE[1];
  } else {
    SIDE = &STREAM->SIDE[0];
  }
  if (FLAGS & STREAM_ADPCM) {
    { u8 *BUFFER = SIDE->BUFFERS[SIDE->PLAYS]; BUFFER += SIDE->PLACE; BYTES = BUFFER; }
    TO = (u8 *)FIRST;
    for (i = (FIRST_COUNT + 13) / 14 * 8; i != 0;) {
      *TO++ = *BYTES++;
      i--;
      SIDE->PLACE++;
      SIDE->PLAYED++;
      GO_ON_AT_END(BYTES)
    }
    TO = (u8 *)SECOND;
    for (i = (SECOND_COUNT + 13) / 14 * 8; i != 0;) {
      *TO++ = *BYTES++;
      i--;
      SIDE->PLACE++;
      SIDE->PLAYED++;
      GO_ON_AT_END(BYTES)
    }
    STREAM->SAMPLES_GIVEN = FIRST_COUNT + SECOND_COUNT;
  } else {
    SAMPLES = (s16 *)((u8 *)SIDE->BUFFERS[SIDE->PLAYS] + (SIDE->PLACE & ~1));
    while (FIRST_COUNT != 0) {
#ifdef PORT_AURORA
      *FIRST++ = (s16)port_get_be16(SAMPLES++);
#else
      *FIRST++ = *SAMPLES++;
#endif
      FIRST_COUNT--;
      STREAM->SAMPLES_GIVEN++;
      SIDE->PLACE += 2;
      SIDE->PLAYED += 2;
      GO_ON_AT_END(SAMPLES)
    }
    while (SECOND_COUNT != 0) {
#ifdef PORT_AURORA
      *SECOND++ = (s16)port_get_be16(SAMPLES++);
#else
      *SECOND++ = *SAMPLES++;
#endif
      SECOND_COUNT--;
      STREAM->SAMPLES_GIVEN++;
      SIDE->PLACE += 2;
      SIDE->PLAYED += 2;
      GO_ON_AT_END(SAMPLES)
    }
  }
  return STREAM->SAMPLES_GIVEN;
}
#pragma pop

// the four functions from here to SndStreamCopied are for streams in the second memory, which the game never uses
#pragma push
#pragma force_active on
#ifdef PORT_AURORA
static void finish_stream_prefetch(u8 INDEX);

void SndStreamPreloadRead(s32 RESULT, DVDFileInfo *FILE_INFO) {
  for (u8 i = 0; i < STREAMS; i++) {
    StreamChannel *STREAM = &SOUND_MANAGER.STREAM[i];
    StreamSide *SIDE = &STREAM->SIDE[0];
    if (!STREAM->FLAGS || !SIDE->FILE || &SIDE->FILE->fi != FILE_INFO) {
      continue;
    }
    if (RESULT >= 0) {
      u32 DEST = SIDE->PLAYED + SOUND_MANAGER.ARAM_PARTS[STREAM->ARAM_PART];
      DCFlushRange(SIDE->BUFFERS[0], STREAM_BUFFER_SIZE);
      ARQPostRequest(SIDE->REQUEST, (lbl_80375AC4++ << 16) | i, ARQ_TYPE_MRAM_TO_ARAM,
                     ARQ_PRIORITY_LOW, (uintptr_t)SIDE->BUFFERS[0], DEST, STREAM_BUFFER_SIZE, NULL);
      SIDE->READ_AT += SIDE->READING;
      SIDE->PLAYED += SIDE->READING;
      finish_stream_prefetch(i);
    }
    return;
  }
}
#else
// a piece of the file is there and goes on to the second memory
void SndStreamPreloadRead(s32 RESULT, u32 FILE_INFO) {
  extern void SndStreamPreloadCopied(void *REQUEST);
  StreamChannel *STREAM;
  s32 i;
  s32 DEST;

  STREAM = SOUND_MANAGER.STREAM;
  for (i = 0; i < STREAMS; STREAM++, i++) {
    if (STREAM->FLAGS != 0 && READS_FILE(&STREAM->SIDE[0], FILE_INFO)) {
      if (RESULT >= 0) {
        STREAM->SIDE[0].READ_AT += STREAM->SIDE[0].READING;
        DEST = STREAM->SIDE[0].PLAYED + SOUND_MANAGER.ARAM_PARTS[STREAM->ARAM_PART];
        DCFlushRange(STREAM->SIDE[0].BUFFERS[0], STREAM_BUFFER_SIZE);
        ARQPostRequest(STREAM->SIDE[0].REQUEST, (lbl_80375AC4++ << 16) | i, ARQ_TYPE_MRAM_TO_ARAM, ARQ_PRIORITY_LOW,
          (u32)STREAM->SIDE[0].BUFFERS[0], DEST, STREAM_BUFFER_SIZE, SndStreamPreloadCopied);
        STREAM->SIDE[0].PLAYED += STREAM->SIDE[0].READING;
      }
      return;
    }
  }
}
#endif
#pragma pop

#pragma push
#pragma use_lmw_stmw on
#pragma opt_lifetimes off
#pragma force_active on
// the piece is copied. reads the next one, or starts the stream once the whole file is over there
#ifdef PORT_AURORA
static void finish_stream_prefetch(u8 INDEX) {
#else
void SndStreamPreloadCopied(void *REQUEST) {
#endif
  StreamChannel *STREAM;
  u32 FILE_SIZE;
  s32 READ_AT;
  s32 READING;

#ifdef PORT_AURORA
  STREAM = &SOUND_MANAGER.STREAM[INDEX];
#else
  STREAM = &SOUND_MANAGER.STREAM[(u8)((ARQReq *)REQUEST)->owner];
#endif
  if (STREAM->SIDE[0].PLAYED >= DiscFileGetLength(STREAM->SIDE[0].FILE)) {
    STREAM->SIDE[0].READ_AT = 0;
    STREAM->SIDE[0].PLAYED = 0;
    STREAM->SIDE[1].READ_AT = 0;
    STREAM->SIDE[1].PLAYED = 0;
    read_first_left(STREAM, 0);
    if (STREAM->SIDES == STREAM_STEREO) {
      read_first_right(STREAM, 1);
    }
  } else {
    FILE_SIZE = DiscFileGetLength(STREAM->SIDE[0].FILE);
    READ_AT = STREAM->SIDE[0].READ_AT;
    READING = (READ_AT + STREAM_BUFFER_SIZE >= FILE_SIZE) ? FILE_SIZE - READ_AT : STREAM_BUFFER_SIZE;
    DiscFileRead(STREAM->SIDE[0].FILE, STREAM->SIDE[0].BUFFERS[0], (READING + 0x1F) & ~0x1F, READ_AT, SndStreamPreloadRead);
    STREAM->SIDE[0].READING = READING;
  }
}
#pragma pop

#pragma push
#pragma force_active on
// a piece came from the second memory, which counts as read from the disc
void SndStreamCopied(void *REQUEST) {
#ifndef PORT_AURORA
  const StreamSide *SIDE = (const StreamSide *)(uptr)((const ARQReq *)REQUEST)->owner;
  SndStreamPieceRead(0, (uptr)&SIDE->FILE->fi);
#endif
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// a piece of a stream is there. at the end of the file the next one comes from where the stream goes on. a stream that doesn't play yet
// starts as soon as all its sides have their first piece
#ifdef PORT_AURORA
void SndStreamPieceRead(s32 RESULT, DVDFileInfo *FILE_INFO) {
#else
void SndStreamPieceRead(s32 RESULT, u32 FILE_INFO) {
#endif
  StreamChannel *STREAM;
  StreamSide *SIDE;
  s32 WHICH;
  s32 i;

  lock();
  for (i = 0; i < STREAMS; i++) {
    STREAM = &SOUND_MANAGER.STREAM[i];
    if (STREAM->FLAGS == 0) {
      continue;
    }
    SIDE = NULL;
    WHICH = 0;
    if (READS_FILE(&STREAM->SIDE[0], FILE_INFO)) {
      SIDE = &STREAM->SIDE[0];
      WHICH = 0;
    }
    if (READS_FILE(&STREAM->SIDE[1], FILE_INFO)) {
      SIDE = &STREAM->SIDE[1];
      WHICH = 1;
    }
    if (SIDE == NULL) {
      continue;
    }
    if (RESULT < 0) {
      goto end;
    }
    SIDE->READ_AT += SIDE->READING;
    SIDE->LENGTHS[1 - SIDE->PLAYS] = SIDE->READING;
    SIDE->READY[0] = 1;
    if (SIDE->READ_AT >= SIDE->SIZE) {
      SIDE->READ_AT = SIDE->LOOP;
      if (STREAM->FLAGS & STREAM_LOOPS) {
        if (WHICH == 0) {
          STREAM->FLAGS &= ~STREAM_READS_LEFT;
        } else {
          STREAM->FLAGS &= ~STREAM_READS_RIGHT;
        }
      } else {
        STREAM->FLAGS |= STREAM_AT_END;
      }
    } else if (WHICH == 0) {
      STREAM->FLAGS &= ~STREAM_READS_LEFT;
    } else {
      STREAM->FLAGS &= ~STREAM_READS_RIGHT;
    }
    if (STREAM->SIDES == STREAM_STEREO) {
      if (SOUND_MANAGER.MUTED == SOUND_WAITS_FOR_STREAMS && STREAM->SIDE[0].READY[0] == 1 && STREAM->SIDE[1].READY[0] == 1) {
        SOUND_MANAGER.MUTED = SOUND_PLAYS;
      }
    } else if (SOUND_MANAGER.MUTED == SOUND_WAITS_FOR_STREAMS && STREAM->SIDE[0].READY[0] == 1) {
      SOUND_MANAGER.MUTED = SOUND_PLAYS;
    }
  }
  for (i = 0; i < STREAMS; i++) {
    STREAM = &SOUND_MANAGER.STREAM[i];
    if (STREAM->FLAGS == 0 || (STREAM->FLAGS & STREAM_PLAYS)) {
      continue;
    }
    if (READS_FILE(&STREAM->SIDE[0], FILE_INFO)) {
      STREAM->SIDE[0].READY[1] = 1;
    }
    if (READS_FILE(&STREAM->SIDE[1], FILE_INFO)) {
      STREAM->SIDE[1].READY[1] = 1;
    }
    if (STREAM->SIDES == STREAM_STEREO) {
      if (STREAM->SIDE[0].READY[1] == 0 || STREAM->SIDE[1].READY[1] == 0) {
        continue;
      }
    } else if (STREAM->SIDE[0].READY[1] == 0) {
      continue;
    }
    STREAM->SIDE[0].PLAYS = 0;
    STREAM->SIDE[1].PLAYS = 0;
    STREAM->SIDE[0].READY[0] = 0;
    STREAM->SIDE[1].READY[0] = 0;
    sndStreamActivate(STREAM->SIDE[0].VOICE);
    if (STREAM->SIDES == STREAM_STEREO) {
      sndStreamActivate(STREAM->SIDE[1].VOICE);
    }
    set_pan(i, STREAM->PAN);
    STREAM->FLAGS |= STREAM_PLAYS;
    break;
  }
end:
  unlock();
}
#pragma pop

// effects
#pragma push
#pragma force_active on
// whether a voice still sounds
s32 SndEffectIsPlaying(s32 INDEX) {
  EffectVoice *VOICE = &SOUND_MANAGER.VOICE[INDEX];
  if (VOICE->USED == 0) {
    return 0;
  }
  return sndFXCheck(VOICE->VOICE) != -1;
}

// returning the element address from an inline gives the mulli/addi/stbx shape
static inline EffectVoice *voice_at(s32 INDEX) {
  return &SOUND_MANAGER.VOICE[INDEX];
}

// lets only the sound below a frequency through, all of it for 0 or from 16000 on
void SndEffectSetLowPass(s32 INDEX, s16 FREQUENCY) {
  u32 VOICE = voice_at(INDEX)->VOICE;

  if (VOICE != NO_VOICE) {
    if (FREQUENCY == 0) {
      sndFXSetFilter(VOICE, 0, 0);
    } else if (FREQUENCY >= 16000) {
      sndFXSetFilter(VOICE, 0, 0);
    } else {
      sndFXSetFilter(VOICE, 1, FREQUENCY);
    }
  }
}

void SndEffectSetSurround(s32 INDEX, u8 SURROUND) {
  u32 VOICE;

  voice_at(INDEX)->SURROUND = SURROUND;
  VOICE = voice_at(INDEX)->VOICE;
  if (VOICE != NO_VOICE) {
    sndFXCtrl(VOICE, SND_MIDICTRL_SPANNING, SURROUND);
  }
}

void SndEffectSetPan(s32 INDEX, u8 PAN) {
  u32 VOICE;
#ifdef FEPOR_RUNTIME
  fepor_sound_trace("pan", "-", INDEX, PAN);
#endif
  voice_at(INDEX)->PAN = PAN;
  VOICE = voice_at(INDEX)->VOICE;
  if (VOICE != NO_VOICE) {
    sndFXCtrl(VOICE, SND_MIDICTRL_PANNING, PAN);
  }
}

void SndEffectSetChorus(s32 INDEX, u8 CHORUS) {
  u32 VOICE = voice_at(INDEX)->VOICE;
  if (VOICE != NO_VOICE) {
    if (CHORUS > 127) {
      CHORUS = 127;
    }
    sndFXCtrl(VOICE, SND_MIDICTRL_CHORUS, CHORUS);
  }
}

void SndEffectSetReverb(s32 INDEX, u8 REVERB) {
  u32 VOICE = voice_at(INDEX)->VOICE;
  if (VOICE != NO_VOICE) {
    if (REVERB > 127) {
      REVERB = 127;
    }
    sndFXCtrl(VOICE, SND_MIDICTRL_REVERB, REVERB);
  }
}

void SndEffectSetVolume(s32 INDEX, s32 VOLUME) {
  EffectVoice *EFFECT;
  s32 VOICE;

  EFFECT = &SOUND_MANAGER.VOICE[INDEX];
  VOICE = EFFECT->VOICE;
  if (VOICE != NO_VOICE) {
    EFFECT->VOLUME = (u8)VOLUME;
    FX_CONTROL(VOICE, SND_MIDICTRL_VOLUME, VOLUME);
    if (SOUND_MANAGER.MUTED != SOUND_PLAYS) {
      FX_CONTROL(VOICE, SND_MIDICTRL_VOLUME, 0);
    }
  }
}

// CHANGE is added to the pitch the voice began with
void SndEffectSetPitch(s32 INDEX, s32 CHANGE) {
  EffectVoice *EFFECT;

  EFFECT = &SOUND_MANAGER.VOICE[INDEX];
  if (EFFECT->VOICE != NO_VOICE) {
    sndFXCtrl14(EFFECT->VOICE, SND_MIDICTRL_PITCHBEND, EFFECT->PITCH + CHANGE);
  }
}

void SndEffectStop(s32 INDEX) {
  EffectVoice *EFFECT = &SOUND_MANAGER.VOICE[INDEX];
  if (EFFECT->USED != 0) {
    sndFXKeyOff(EFFECT->VOICE);
    EFFECT->USED = 0;
  }
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// starts an effect and returns its voice, -1 without one. when all voices are used it takes the first that isn't more important. the same
// sample doesn't start twice in a frame, and a few frames later it is lower and softer, so that many at once don't add up
s32 SndEffectStart(s32 SAMPLE, s32 PRIORITY, s32 VOLUME, s32 PAN) {
  s32 ID;
  EffectVoice *VOICES;
  EffectVoice *VOICE;
  EffectVoice *OTHER;
  s32 i;
  s32 j;
  s32 PITCH;
  s32 START_VOLUME;
#ifdef FEPOR_RUNTIME
  fepor_sound_trace("voice", "-", SAMPLE, (u8)VOLUME << 8 | (u8)PAN);
#endif

  VOICES = SOUND_MANAGER.VOICE;
  for (i = 0, VOICE = VOICES; i < EFFECT_VOICES; i++, VOICE++) {
    if (VOICE->USED == 0) {
      break;
    }
  }
  if (i >= EFFECT_VOICES) {
    for (i = 0, VOICE = VOICES; i < EFFECT_VOICES; i++, VOICE++) {
      if (VOICE->PRIORITY <= (u8)PRIORITY) {
        break;
      }
    }
    if (i >= EFFECT_VOICES) {
      return -1;
    }
  }
  ID = (u16)SAMPLE;
  PITCH = 0x2000;
  START_VOLUME = 127;
  for (j = 0, OTHER = VOICES; j < EFFECT_VOICES; j++, OTHER++) {
    if (OTHER->USED != 0 && OTHER->SAMPLE == ID) {
      if (OTHER->AGE == 0) {
        return -1;
      }
      if (OTHER->AGE < 4) {
        PITCH -= 0x400;
        START_VOLUME -= 30;
      }
    }
  }
  if (PITCH < 0) {
    PITCH += 0x4000;
  }
  if (START_VOLUME < 0) {
    START_VOLUME = 0;
  }
  VOICE->USED = 0;
  lock();
  VOICE->VOICE = sndFXStartEx(SAMPLE, START_VOLUME, PAN_CENTER, 0);
#ifdef FEPOR_RUNTIME
  if (getenv("FEPOR_AUDIO_TRACE"))
    fprintf(stderr, "fepor: effect voice %llu %d %x %d\n", fepor_audio_dump_frames(),
            SAMPLE, (u32)VOICE->VOICE, PAN);
#endif
  FX_CONTROL(VOICE->VOICE, SND_MIDICTRL_VOLUME, VOLUME);
  sndFXCtrl14(VOICE->VOICE, SND_MIDICTRL_PITCHBEND, PITCH);
  FX_CONTROL(VOICE->VOICE, SND_MIDICTRL_PANNING, PAN);
  unlock();
  if (VOICE->VOICE == NO_VOICE) {
    return -1;
  }
  VOICE->USED = 1;
  VOICE->PRIORITY = (u8)PRIORITY;
  VOICE->VOLUME = (u8)VOLUME;
  VOICE->PAN = (u8)PAN;
  VOICE->SURROUND = 0;
  VOICE->SAMPLE = ID;
  VOICE->AGE = 0;
  VOICE->PITCH = PITCH;
  if (SOUND_MANAGER.MUTED != SOUND_PLAYS) {
    FX_CONTROL(VOICE->VOICE, SND_MIDICTRL_VOLUME, 0);
  }
  return i;
}
#pragma pop

// sequences
#pragma push
#pragma force_active on
// a tick of the sequences: the two controls that all songs can use for a slow wave, and the end of songs that are over
void SndSequencesTick(void) {
  SoundSequence *SEQUENCE;
  s32 i;
  s32 j;

  lbl_80375AB8 += lbl_803750D8;
  if (lbl_803750D8 > 0) {
    if (lbl_80375AB8 > 12700) {
      lbl_803750D8 = -lbl_803750D8;
      lbl_80375AB8 = 12700;
    }
  } else if (lbl_80375AB8 < -12800) {
    lbl_803750D8 = -lbl_803750D8;
    lbl_80375AB8 = -12800;
  }
  SEQUENCE = SOUND_MANAGER.SEQUENCE;
  for (i = 0; i < SEQUENCES; i++, SEQUENCE++) {
    if (SEQUENCE->SONG != NULL && SEQUENCE->ID != NO_VOICE) {
      if (lbl_80375AB8 >= 0) {
        for (j = 0; j < 16; j++) {
          sndSeqSetMidiCtrl(SEQUENCE->ID, j, 0x7F, lbl_80375AB8 / 200);
          sndSeqSetMidiCtrl(SEQUENCE->ID, j, 0x7E, 0);
        }
      } else {
        for (j = 0; j < 16; j++) {
          sndSeqSetMidiCtrl(SEQUENCE->ID, j, 0x7F, 0);
          sndSeqSetMidiCtrl(SEQUENCE->ID, j, 0x7E, -lbl_80375AB8 / 200);
        }
      }
      if (sndSeqGetValid(SEQUENCE->ID) != 1) {
        SEQUENCE->SONG->USED |= 2;
        sndSeqStop(SEQUENCE->ID);
        SEQUENCE->ID = -1;
      }
    }
  }
}

u8 SndSequenceIsPlaying(s32 INDEX) {
  return sndSeqGetValid(SOUND_MANAGER.SEQUENCE[INDEX].ID) != 0;
}

void SndSequenceSetVolume(s32 INDEX, u8 VOLUME) {
  SoundSequence *SEQUENCE = &SOUND_MANAGER.SEQUENCE[INDEX];
  if (sndSeqGetValid(SEQUENCE->ID)) {
    if (VOLUME > 127) {
      VOLUME = 127;
    }
    SEQUENCE->VOLUME = VOLUME;
    sndSeqVolume(SEQUENCE->VOLUME, 0, SEQUENCE->ID, 0);
    if (SOUND_MANAGER.MUTED != SOUND_PLAYS) {
      sndSeqVolume(0, 0, SEQUENCE->ID, 0);
    }
  }
}

// fades a sequence out and pauses it
void SndSequencePause(s32 INDEX) {
  SoundSequence *SEQUENCE = SOUND_MANAGER.SEQUENCE;
  if (sndSeqGetValid(SEQUENCE[INDEX].ID)) {
    sndSeqVolume(0, SOUND_MANAGER.PAUSE_TIME, SEQUENCE[INDEX].ID, SND_SEQVOL_PAUSE);
  }
}

void SndSequenceStop(s32 INDEX) {
  SoundSequence *SEQUENCE = SOUND_MANAGER.SEQUENCE;
  if (sndSeqGetValid(SEQUENCE[INDEX].ID)) {
    sndSeqStop(SEQUENCE[INDEX].ID);
    SEQUENCE[INDEX].ID = -1;
  }
}

// a paused sequence goes on
void SndSequenceResume(s32 INDEX) {
  SoundSequence *SEQUENCE = &SOUND_MANAGER.SEQUENCE[INDEX];
  if (sndSeqGetValid(SEQUENCE->ID)) {
    sndSeqContinue(SEQUENCE->ID);
    sndSeqVolume(SEQUENCE->VOLUME, 0, SEQUENCE->ID, 0);
  }
}

static inline SongEntry *find_song(u32 SONG) {
  u16 NUMBER = (u8)SONG;
  SongEntry *ENTRY;
  for (ENTRY = SOUND_MANAGER.SONGS; ; ENTRY = ENTRY->NEXT) {
    if (ENTRY == NULL) return NULL;
    if (ENTRY->NUMBER == NUMBER) break;
  }
  return ENTRY;
}

// starts a song. SONG has its place in the .slib file in the lowest byte, above that the song in its group, then the group
void SndSequenceStart(s32 INDEX, u32 SONG) {
  SoundSequence *SEQUENCE;
  SongEntry *ENTRY;

  SEQUENCE = &SOUND_MANAGER.SEQUENCE[INDEX];
  if (sndSeqGetValid(SEQUENCE->ID) == 1) {
    sndSeqStop(SEQUENCE->ID);
  }
  SEQUENCE->VOLUME = 127;
  ENTRY = find_song(SONG);
  if (ENTRY != NULL) {
    SEQUENCE->SONG = ENTRY;
    ENTRY->GROUP = (u8)(SONG >> 16);
    ENTRY->SONG = (u8)(SONG >> 8);
    SEQUENCE->TRACKS = -1;
    SEQUENCE->ID = sndSeqPlayEx(ENTRY->GROUP, ENTRY->SONG, ENTRY->DATA, 0, 0);
    sndSeqVolume(SEQUENCE->VOLUME, 0, SEQUENCE->ID, 0);
    sndSeqContinue(SEQUENCE->ID);
    sndSeqMute(SEQUENCE->ID, SEQUENCE->TRACKS, 0);
#ifdef FEPOR_RUNTIME
    if (getenv("FEPOR_AUDIO_TRACE"))
      fprintf(stderr, "fepor: music sequence %llu %x %x\n", fepor_audio_dump_frames(),
              SONG, (u32)SEQUENCE->ID);
#endif
  }
}

// the disc can be read again. the sound comes back at once, or when a stream that waits for its next piece has got it
void SndUnmute(void) {
  s32 WAITS;
  s32 i;
  StreamChannel *STREAM;
  u16 FLAGS;

  if (sndIsInstalled() && SOUND_MANAGER.MUTED == SOUND_MUTED) {
    WAITS = 0;
    STREAM = SOUND_MANAGER.STREAM;
    for (i = 0; i < STREAMS; i++) {
      FLAGS = STREAM[i].FLAGS;
      if ((FLAGS & STREAM_PLAYS) && !(FLAGS & STREAM_IN_ARAM) && !(FLAGS & STREAM_PAUSED)) {
        if (FLAGS & STREAM_READS_LEFT) {
          WAITS = 1;
        }
        if (STREAM[i].SIDES == STREAM_STEREO && (FLAGS & STREAM_READS_RIGHT)) {
          WAITS = 1;
        }
      }
    }
    if (WAITS) {
      SOUND_MANAGER.MUTED = SOUND_WAITS_FOR_STREAMS;
    } else {
      SOUND_MANAGER.MUTED = SOUND_PLAYS;
    }
  }
}

// the disc can't be read, everything goes silent
void SndMute(void) {
  if (SOUND_MANAGER.MUTED == SOUND_PLAYS) {
    SOUND_MANAGER.MUTED = SOUND_MUTED;
  }
}

// 1 for stereo, 0 for mono
void SndSetOutput(s32 MODE) {
  SOUND_MANAGER.OUTPUT = MODE;
  sndOutputMode(MODE);
}
#pragma pop

// files
#pragma push
#pragma use_lmw_stmw on
// loads a file from its name and the end of it, NULL when that doesn't work
static inline void *load_file(char *NAME, const char *EXTENSION) {
  u32 LENGTH;
  void *LOADED;
  u32 SIZE;
  void *DATA;

  sprintf(lbl_80323AA8, "%s%s", NAME, EXTENSION);
  LOADED = DiscFileOpen(lbl_80323AA8, 2, 0);
  if (LOADED == NULL) {
    return NULL;
  }
  LENGTH = DiscFileGetLength(LOADED);
  if (LENGTH == 0) {
    return NULL;
  }
  SIZE = (LENGTH + 0x1F) & ~0x1F;
  DATA = ArenaAlloc(SIZE, "", 0);
  if (DATA == NULL) {
    return NULL;
  }
  if (DiscFileReadAndWait(LOADED, DATA, SIZE, 0) <= 0) {
    ArenaFree(DATA);
    return NULL;
  }
  DiscFileClose(LOADED);
  return DATA;
}

#pragma force_active on
// loads a library of songs and its two tables. the songs lie one after the other, each with its size in front of it and -1 at the end
s32 SndLoadSongs(char *NAME) {
  s32 *LOADED;
  s32 SIZE;
  SongEntry *ENTRY;
  SongEntry *LAST;
  s16 NUMBER;

  if (SOUND_MANAGER.LIBRARIES >= SOUND_BANKS) {
    return 0;
  }
  LOADED = load_file(NAME, ".slib");
  if (LOADED == NULL) {
    return 0;
  }
  SOUND_MANAGER.SONG_LIBRARIES[SOUND_MANAGER.LIBRARIES] = LOADED;
  while (1) {
#ifdef __MWERKS__
    SIZE = *LOADED;
#else
    SIZE = port_get_be32(LOADED);
#endif
    if ((u32)SIZE == 0xFFFFFFFF) {
      break;
    }
    ENTRY = ArenaAlloc(sizeof(*ENTRY), "", 0);
    if (ENTRY == NULL) {
      while (1) {}
    }
    NUMBER = 0;
    if (SOUND_MANAGER.SONGS == NULL) {
      SOUND_MANAGER.SONGS = ENTRY;
    } else {
      LAST = SOUND_MANAGER.SONGS;
      while (1) {
        NUMBER++;
        if (LAST->NEXT == NULL) {
          break;
        }
        LAST = LAST->NEXT;
      }
      LAST->NEXT = ENTRY;
    }
    ENTRY->USED = 1;
    ENTRY->NUMBER = NUMBER;
    ENTRY->GROUP = 0;
    ENTRY->SONG = 0;
    ENTRY->DATA = LOADED + 8;
    ENTRY->NEXT = NULL;
    LOADED = (s32 *)((u8 *)LOADED + SIZE);
  }
  LOADED = load_file(NAME, ".stbl");
  if (LOADED == NULL) {
    return 0;
  }
  SOUND_MANAGER.SONG_TABLES[SOUND_MANAGER.LIBRARIES] = LOADED;
  LOADED = load_file(NAME, ".etbl");
  if (LOADED == NULL) {
    return 0;
  }
  SOUND_MANAGER.EFFECT_TABLES[SOUND_MANAGER.LIBRARIES] = LOADED;
  SOUND_MANAGER.LIBRARIES++;
  return 1;
}
#pragma pop

#pragma push
#pragma force_active on
// whether the sound thread has loaded all the groups SndLoadCommonGroups asked for
s32 SndCommonGroupsLoaded(void) {
#ifdef FEPOR_RUNTIME
  return !fepor_audio_bank_pending(COMMON_GROUP_QUEUE, -1);
#else
  s32 i;

  for (i = 0; i < 16; i++) {
    if (COMMON_GROUP_QUEUE[i] != 0) {
      return 0;
    }
  }
  return 1;
#endif
}

// asks for the groups 1, 2 and 6 to 11 of the third bank
s32 SndLoadCommonGroups(void) {
#ifdef FEPOR_RUNTIME
  const BOOL LEVEL = OSDisableInterrupts();
#endif
  COMMON_GROUP_QUEUE[0] = 1 + 1;
  COMMON_GROUP_QUEUE[1] = 2 + 1;
  COMMON_GROUP_QUEUE[2] = 6 + 1;
  COMMON_GROUP_QUEUE[3] = 7 + 1;
  COMMON_GROUP_QUEUE[4] = 8 + 1;
  COMMON_GROUP_QUEUE[5] = 9 + 1;
  COMMON_GROUP_QUEUE[6] = 10 + 1;
  COMMON_GROUP_QUEUE[7] = 11 + 1;
#ifdef FEPOR_RUNTIME
  OSRestoreInterrupts(LEVEL);
#endif
  return 1;
}

// musyx takes the samples of a group in pieces. this one is for the third bank, SndReadMagicSamples for the second
void *SndReadEtcSamples(u32 OFFSET, u32 SIZE) {
  if (DVDReadPrio(SOUND_DVD, SOUND_MANAGER.DVD_BUFFER, SIZE, OFFSET, 2) <= 0) {
    return 0;
  }
  return SOUND_MANAGER.DVD_BUFFER;
}

// how many groups of the second bank are asked for
s32 SndCountGroups(void) {
  s32 COUNT = 0;
  s32 i;

  for (i = 0; i < 16; i++) {
    if (GROUPS_WANTED[i] != 0) {
      COUNT++;
    }
  }
  return COUNT;
}

// whether one of them was asked for
s32 SndGroupIsWanted(u8 BANK) {
  s32 i;

  for (i = 0; i < 16; i++) {
    if (GROUPS_WANTED[i] == (u8)(BANK + 1)) {
      return 1;
    }
  }
  return 0;
}

// whether one is loaded, or all of them for 0
u8 SndGroupIsLoaded(u8 BANK) {
#ifdef FEPOR_RUNTIME
  return !fepor_audio_bank_pending(GROUP_QUEUE, BANK == 0 ? -1 : (u8)(BANK + 1));
#else
  s32 i;

  if (BANK == 0) {
    for (i = 0; i < 16; i++) {
      if (GROUP_QUEUE[i] != 0) {
        return 0;
      }
    }
    return 1;
  }
  BANK++;
  for (i = 0; i < 16; i++) {
    if (BANK == GROUP_QUEUE[i]) {
      return 0;
    }
  }
  return 1;
#endif
}

// throws the groups of the second bank away. musyx frees groups from the last one on
s32 SndFreeGroups(void) {
  u32 i;
  while (SOUND_MANAGER.GROUPS[SAMPLES_MAGIC] != 0) {
    sndPopGroup();
    SOUND_MANAGER.GROUPS[SAMPLES_MAGIC]--;
  }
  for (i = 0; i < 16; i++) { GROUPS_WANTED[i] = 0; }
  return 1;
}

// asks the sound thread for a group of the second bank, the sounds of a unit or an effect. returns 0 when somebody has asked before
s32 SndLoadGroup(u8 BANK) {
  s32 i;
  s32 COUNT;

  for (i = 0; i < 16; i++) {
    if (GROUPS_WANTED[i] == 0) {
      GROUPS_WANTED[i] = BANK + 1;
      break;
    }
  }
  BANK++;
  COUNT = 0;
  for (i = 0; i < 16; i++) {
    if (GROUPS_WANTED[i] == BANK) {
      COUNT++;
    }
  }
  if (COUNT > 1) {
    return 0;
  }
#ifdef FEPOR_RUNTIME
  const BOOL LEVEL = OSDisableInterrupts();
#endif
  for (i = 0; i < 16; i++) {
    if (GROUP_QUEUE[i] == 0) {
      break;
    }
  }
  GROUP_QUEUE[i] = BANK;
#ifdef FEPOR_RUNTIME
  OSRestoreInterrupts(LEVEL);
#endif
  return 1;
}

void *SndReadMagicSamples(u32 OFFSET, u32 SIZE) {
  if (DVDReadPrio(SOUND_DVD, SOUND_MANAGER.DVD_BUFFER, SIZE, OFFSET, 2) <= 0) {
    return 0;
  }
  return SOUND_MANAGER.DVD_BUFFER;
}

void SndLoadNothing(void) {
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
#ifdef FEPOR_RUNTIME
static void *read_bank_samples(DVDFileInfo *FILE_INFO, void *(*READ)(u32, u32)) {
  const u32 SIZE = FILE_INFO->length;
  u8 *DATA = malloc(SIZE);
  if (!DATA) {
    return NULL;
  }
  if (!READ) {
    if (DVDReadPrio(FILE_INFO, DATA, SIZE, 0, 2) == (s32)SIZE) {
      return DATA;
    }
  } else {
    for (u32 OFFSET = 0; OFFSET < SIZE;) {
      const u32 COUNT = SIZE - OFFSET < 0x20000 ? SIZE - OFFSET : 0x20000;
      void *CHUNK = READ(OFFSET, COUNT);
      if (!CHUNK) {
        free(DATA);
        return NULL;
      }
      memcpy(DATA + OFFSET, CHUNK, COUNT);
      OFFSET += COUNT;
    }
    return DATA;
  }
  free(DATA);
  return NULL;
}

static void push_bank_file(DVDFileInfo *FILE_INFO, void *PROJECT, u16 ID, void *DIRECTORY,
                           void *POOL) {
  // finish dvd reads before taking the mixer lock
  void *SAMPLES = read_bank_samples(FILE_INFO, NULL);
  if (SAMPLES) {
    sndPushGroup(PROJECT, ID, SAMPLES, DIRECTORY, POOL);
    free(SAMPLES);
  }
}
#endif

#pragma force_active on
// hands groups of the common bank to musyx, which reads their samples through SndReadCommonSamples. GROUPS is a list that ends with 0xFF, or NULL
// for the first six
s32 SndPushCommonGroups(u8 *GROUPS) {
  extern void *SndReadCommonSamples(u32 OFFSET, u32 SIZE);
  s32 i;
  void *LOADED;

  if (SOUND_MANAGER.BANKS >= SOUND_BANKS) {
    return 0;
  }
  LOADED = DiscFileOpen(SOUND_MANAGER.SAMPLES[SAMPLES_COMMON], 2, 0);
  if (LOADED == NULL) {
    return 0;
  }
  lbl_80375ABC = (DiscFileGetLength(LOADED) + 0x1F) & ~0x1F;
  if (lbl_80375ABC == 0) {
    return 0;
  }
#ifndef FEPOR_RUNTIME
  sndSetSampleDataUploadCallback(SndReadCommonSamples, SAMPLE_CHUNK);
#endif
  if (DVDOpen(SOUND_MANAGER.SAMPLES[SAMPLES_COMMON], SOUND_DVD) == 0) {
    return 0;
  }
#ifdef FEPOR_RUNTIME
  void *SAMPLES = read_bank_samples(SOUND_DVD, SndReadCommonSamples);
  if (!SAMPLES) {
    DVDClose(SOUND_DVD);
    return 0;
  }
#else
#define SAMPLES 0
#endif
  SOUND_MANAGER.GROUPS[SAMPLES_COMMON] = 0;
  if (GROUPS != NULL) {
    while (*GROUPS != 0xFF) {
      sndPushGroup(SOUND_MANAGER.PROJECTS[SAMPLES_COMMON], *GROUPS, SAMPLES, SOUND_MANAGER.DIRECTORIES[SAMPLES_COMMON], SOUND_MANAGER.POOLS[SAMPLES_COMMON]);
      GROUPS++;
      SOUND_MANAGER.GROUPS[SAMPLES_COMMON]++;
    }
  } else {
    for (i = 0; i < 6; i++) {
      if (sndPushGroup(SOUND_MANAGER.PROJECTS[SAMPLES_COMMON], i, SAMPLES, SOUND_MANAGER.DIRECTORIES[SAMPLES_COMMON], SOUND_MANAGER.POOLS[SAMPLES_COMMON]) == 1) {
        SOUND_MANAGER.GROUPS[SAMPLES_COMMON]++;
        SOUND_MANAGER.GROUPS_PUSHED++;
      }
    }
  }
#ifdef FEPOR_RUNTIME
  free(SAMPLES);
#else
#undef SAMPLES
#endif
  DVDClose(SOUND_DVD);
  SOUND_MANAGER.GROUPS[SOUND_MANAGER.BANKS] = 0;
  return 1;
}
#pragma pop

#pragma push
#pragma opt_common_subs off
#pragma use_lmw_stmw on
#pragma force_active on
// loads the descriptions of the three banks and notes where their samples are
s32 SndLoadBanks(char *NAME) {
  void *LOADED;

  LOADED = load_file(NAME, ".pool");
  if (LOADED == NULL) {
    return 0;
  }
  SOUND_MANAGER.POOLS[SAMPLES_COMMON] = LOADED;
  LOADED = load_file(NAME, ".proj");
  if (LOADED == NULL) {
    return 0;
  }
  SOUND_MANAGER.PROJECTS[SAMPLES_COMMON] = LOADED;
  LOADED = load_file(NAME, ".sdir");
  if (LOADED == NULL) {
    return 0;
  }
  SOUND_MANAGER.DIRECTORIES[SAMPLES_COMMON] = LOADED;
  sprintf(lbl_80323AA8, "%s%s", NAME, ".samp");
  strcpy(SOUND_MANAGER.SAMPLES[SAMPLES_COMMON], lbl_80323AA8);
  LOADED = load_file(NAME, "_etc.pool");
  if (LOADED == NULL) {
    return 0;
  }
  SOUND_MANAGER.POOLS[SAMPLES_ETC] = LOADED;
  LOADED = load_file(NAME, "_etc.proj");
  if (LOADED == NULL) {
    return 0;
  }
  SOUND_MANAGER.PROJECTS[SAMPLES_ETC] = LOADED;
  LOADED = load_file(NAME, "_etc.sdir");
  if (LOADED == NULL) {
    return 0;
  }
  SOUND_MANAGER.DIRECTORIES[SAMPLES_ETC] = LOADED;
  sprintf(lbl_80323AA8, "%s%s", NAME, "_etc.samp");
  strcpy(SOUND_MANAGER.SAMPLES[SAMPLES_ETC], lbl_80323AA8);
  LOADED = load_file(NAME, "_magic.pool");
  if (LOADED == NULL) {
    return 0;
  }
  SOUND_MANAGER.POOLS[SAMPLES_MAGIC] = LOADED;
  LOADED = load_file(NAME, "_magic.proj");
  if (LOADED == NULL) {
    return 0;
  }
  SOUND_MANAGER.PROJECTS[SAMPLES_MAGIC] = LOADED;
  LOADED = load_file(NAME, "_magic.sdir");
  if (LOADED == NULL) {
    return 0;
  }
  SOUND_MANAGER.DIRECTORIES[SAMPLES_MAGIC] = LOADED;
  sprintf(lbl_80323AA8, "%s%s", NAME, "_magic.samp");
  strcpy(SOUND_MANAGER.SAMPLES[SAMPLES_MAGIC], lbl_80323AA8);
  return 1;
}
#pragma pop

#pragma push
#pragma force_active on
// the samples of the common bank for musyx. after a reset they are still at the end of the memory, where SndKeepSamples has put them
void *SndReadCommonSamples(u32 OFFSET, u32 SIZE) {
  if ((OSGetResetCode() >> 31) && (OSGetResetCode() & 0x100)) {
#ifdef PORT_AURORA
    MemCopyWords2(SOUND_MANAGER.DVD_BUFFER, OSPhysicalToCached((0x01200000 - (u32)lbl_80375ABC) + OFFSET), SIZE);
#else
    MemCopyWords2(SOUND_MANAGER.DVD_BUFFER, (void *)((0x81200000 - ((u32)lbl_80375ABC)) + OFFSET), SIZE);
#endif
    DCFlushRange(SOUND_MANAGER.DVD_BUFFER, SIZE);
    return SOUND_MANAGER.DVD_BUFFER;
  }
  if (DVDReadPrio(SOUND_DVD, SOUND_MANAGER.DVD_BUFFER, SIZE, OFFSET, 2) <= 0) {
    return NULL;
  }
  return SOUND_MANAGER.DVD_BUFFER;
}

// runs at each retrace
void SndRetrace(void) {
  SndStreamsRead();
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
static inline void stop_voice(s32 INDEX) {
  EffectVoice *EFFECT = &SOUND_MANAGER.VOICE[INDEX];
  if (EFFECT->USED != 0) {
    sndFXKeyOff(EFFECT->VOICE);
    EFFECT->USED = 0;
  }
}

static inline void tick_voices(void) {
  EffectVoice *EFFECT;
  s32 i;
  EFFECT = SOUND_MANAGER.VOICE;
  for (i = 0; i < EFFECT_VOICES; i++, EFFECT++) {
    if (EFFECT->USED != 0) {
      EFFECT->AGE++;
      if (sndFXCheck(SOUND_MANAGER.VOICE[i].VOICE) == 0xffffffff) {
        stop_voice(i);
      }
    }
  }
}

#pragma opt_strength_reduction off
#pragma force_active on
// the tick of the library
void SndTick(void) {
  SndSequencesTick();
  tick_voices();
  SndStreamsTick();
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
static inline void set_up_reverb_hi(ReverbHi *REVERB, f32 COLORATION, f32 DAMPING, f32 PRE_DELAY, f32 TIME) {
  REVERB->tempDisableFX = 0;
  REVERB->time = TIME;
  REVERB->preDelay = PRE_DELAY;
  REVERB->damping = DAMPING;
  REVERB->coloration = COLORATION;
  REVERB->crosstalk = COLORATION;
  REVERB->mix = 0.8f;
  sndAuxCallbackPrepareReverbHI(REVERB);
}

static inline void set_up_reverb_std(ReverbStd *REVERB, f32 PRE_DELAY, f32 TIME) {
  REVERB->tempDisableFX = 0;
  REVERB->time = TIME;
  REVERB->preDelay = PRE_DELAY;
  REVERB->damping = 0.5f;
  REVERB->coloration = 0.5f;
  REVERB->mix = 0.5f;
  sndAuxCallbackPrepareReverbSTD(REVERB);
}

static inline void *allocate(u32 SIZE) { return ArenaAlloc(SIZE, "", 0); }

#ifdef PORT_AURORA
static void *sound_thread(void *CONTEXT) {
  extern void SndThread(void);
  SndThread();
  return NULL;
}
#define SOUND_THREAD sound_thread
#else
#define SOUND_THREAD SndThread
#endif

// the parameters have no prototype in the original's file, so the zero is a word
#ifdef FEPOR_RUNTIME
#define RING_BYTES() sndStreamAllocLength(STREAM_VOICE_SAMPLES, 0)
#else
#define RING_BYTES() ((*(u32 (*)(s32, s32))&sndStreamAllocLength)(STREAM_VOICE_SAMPLES, 0))
#endif

#pragma opt_propagation off
#pragma force_active on
// starts musyx with reverb and chorus, makes the tables and buffers of this file and starts the thread that loads groups of samples. two
// more effects are set up and never used. without memory everything stops here
void SndInit(void) {
  extern void SndThread();
  EffectVoice *VOICE;
  SoundSequence *SEQUENCE;
  SoundSequence *ENTRY;
  StreamChannel *STREAM;
  void *BUFFER;
  s32 i;

  init_hardware();
  sndInit(0x40, 0x40, 0x40, 1, 1, ARAM_FOR_SAMPLES);
  set_up_reverb_hi(&lbl_8031CBB8, 0.0f, 0.7f, 0.1f, 1.5f);
  set_up_reverb_std(&lbl_8031CD98, 0.1f, 2.0f);
  lbl_8031CEEC.baseDelay = 10;
  lbl_8031CEEC.variation = 0;
  lbl_8031CEEC.period = 500;
  sndAuxCallbackPrepareChorus(&lbl_8031CEEC);
  lbl_8031CF88.delay[0] = 150;
  lbl_8031CF88.delay[1] = 150;
  lbl_8031CF88.delay[2] = 50;
  lbl_8031CF88.feedback[0] = 30;
  lbl_8031CF88.feedback[1] = 30;
  lbl_8031CF88.feedback[2] = 30;
  lbl_8031CF88.output[0] = 50;
  lbl_8031CF88.output[1] = 50;
  lbl_8031CF88.output[2] = 50;
  sndAuxCallbackPrepareDelay(&lbl_8031CF88);
  sndSetAuxProcessingCallbacks(0, sndAuxCallbackReverbHI, &lbl_8031CBB8, 0xFF, 0, sndAuxCallbackChorus, &lbl_8031CEEC, 0xFF, 0);
  sndVolume(127, 0, 0xFF);
  SOUND_MANAGER.OUTPUT = 1;
  sndOutputMode(1);
#ifdef PORT_AURORA
  SOUND_MANAGER.DMA_CALLBACK = AIRegisterDMACallback(SndOutputBlockDone);
  SOUND_MANAGER.DMA_DATA = (u8 *)fepor_ai_dma_buffer();
#else
  SOUND_MANAGER.DMA_CALLBACK = (void (*)(void))AIRegisterDMACallback(SndOutputBlockDone);
  SOUND_MANAGER.DMA_DATA = (u8 *)(AIGetDMAStartAddr() | 0x80000000);
#endif
  SOUND_MANAGER.DMA_SIZE = AIGetDMALength();
  if (SOUND_MANAGER.DMA_SIZE > 0x280) {
    OSReport("sound:dma_length overflow !!\n");
    while (1) {}
  }
  SOUND_MANAGER.OUTPUT_BLOCK = 0;
  SOUND_MANAGER.OUTPUT_PLACE = 0;
  SOUND_MANAGER.RESUME_TIME = 10;
  SOUND_MANAGER.PAUSE_TIME = 500;
  SOUND_MANAGER.BANKS = 0;
  SOUND_MANAGER.LIBRARIES = 0;
  SOUND_MANAGER.MUTED = SOUND_PLAYS;
  SOUND_MANAGER.ARAM_PART_COUNT = 0;
  SOUND_MANAGER.GROUPS_PUSHED = 0;
  SOUND_MANAGER.DVD_BUFFER = ArenaAlloc(SAMPLE_CHUNK, "", 0);
  SOUND_MANAGER.SONGS = 0;
  SEQUENCE = allocate(SEQUENCES * sizeof(*SEQUENCE));
  SOUND_MANAGER.SEQUENCE = SEQUENCE;
  if (SEQUENCE == NULL) {
    while (1) {}
  }
  ENTRY = SEQUENCE;
  for (i = 0; i < SEQUENCES; i++, ENTRY++) {
    ENTRY->ID = -1;
    ENTRY->SONG = 0;
  }
  VOICE = SOUND_MANAGER.VOICE = ArenaAlloc(EFFECT_VOICES * sizeof(*VOICE), "", 0);
  if (VOICE == NULL) {
    while (1) {}
  }
  for (i = 0; i < EFFECT_VOICES; i++, VOICE++) {
    VOICE->USED = 0;
    VOICE->VOICE = -1;
    VOICE->PRIORITY = 0;
    VOICE->VOLUME = 127;
    VOICE->PAN = PAN_CENTER;
  }
  if ((SOUND_MANAGER.STREAM = ArenaAlloc(STREAMS * sizeof(*STREAM), "", 0)) == NULL) {
    while (1) {}
  }
  STREAM = SOUND_MANAGER.STREAM;
  for (i = 0; i < STREAMS; i++, STREAM++) {
    STREAM->FLAGS = 0;
    if ((BUFFER = ArenaAlloc(STREAM_BUFFER_SIZE, "", 0)) == NULL) {
      while (1) {}
    }
    STREAM->SIDE[0].BUFFERS[0] = BUFFER;
    if ((BUFFER = ArenaAlloc(STREAM_BUFFER_SIZE, "", 0)) == NULL) {
      while (1) {}
    }
    STREAM->SIDE[0].BUFFERS[1] = BUFFER;
    if ((BUFFER = ArenaAlloc(RING_BYTES(), "", 0)) == NULL) {
      while (1) {}
    }
    STREAM->SIDE[0].RING = BUFFER;
    if ((BUFFER = ArenaAlloc(STREAM_BUFFER_SIZE, "", 0)) == NULL) {
      while (1) {}
    }
    STREAM->SIDE[1].BUFFERS[0] = BUFFER;
    if ((BUFFER = ArenaAlloc(STREAM_BUFFER_SIZE, "", 0)) == NULL) {
      while (1) {}
    }
    STREAM->SIDE[1].BUFFERS[1] = BUFFER;
    if ((BUFFER = ArenaAlloc(RING_BYTES(), "", 0)) == NULL) {
      while (1) {}
    }
    STREAM->SIDE[1].RING = BUFFER;
  }
  {
    SoundManager *MANAGER = &SOUND_MANAGER;
    MANAGER->AUX_A = sndAuxCallbackReverbHI;
    MANAGER->AUX_A_DATA = &lbl_8031CBB8;
    MANAGER->AUX_A_INDEX = 0xFF;
    MANAGER->AUX_A_USER = 0;
    MANAGER->AUX_B = sndAuxCallbackChorus;
    MANAGER->AUX_B_DATA = &lbl_8031CEEC;
    MANAGER->AUX_B_INDEX = 0xFF;
    MANAGER->AUX_B_USER = 0;
  }
  memset(GROUP_QUEUE, 0, 0x40);
  memset(COMMON_GROUP_QUEUE, 0, 0x40);
  memset(GROUPS_WANTED, 0, 0x10);
  if (OSCreateThread(lbl_8031CFE8, SOUND_THREAD, NULL, lbl_8031D300 + STACK_SIZE, STACK_SIZE, 16, 1) == 0) {
    while (1) {}
  }
  OSResumeThread(lbl_8031CFE8);
}
#pragma pop

#pragma push
#pragma opt_propagation off
#pragma force_active on
// before a reset: the samples of the common bank go back to the end of the memory, which the reset leaves alone, so that they needn't
// be read from the disc again
void SndKeepSamples(void) {
  extern void SndKeepSamplesDone();
  ARQRequest REQUEST;
  u8 *DEST;
  u32 SIZE;
  u32 SOURCE;
  u32 BASE;

  if (lbl_80375ABC != 0) {
    SIZE = lbl_80375ABC;
    BASE = ARGetBaseAddress();
#ifdef PORT_AURORA
    DEST = OSPhysicalToCached(0x01200000 - SIZE);
#else
    DEST = (u8 *)0x81200000 - SIZE;
#endif
    lbl_80375AC0 = 1;
    SOURCE = BASE + 0x500;
    CacheStopThread();
    OSCancelThread(lbl_8031CFE8);
#ifdef FEPOR_RUNTIME
    fepor_join_cancelled_thread(lbl_8031CFE8);
#endif
    ARQFlushQueue();
    DCInvalidateRange(DEST, SIZE);
#ifdef PORT_AURORA
    ARQPostRequest(&REQUEST, 0, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW, SOURCE, (uintptr_t)DEST, SIZE, NULL);
    SndKeepSamplesDone();
#else
    ARQPostRequest(&REQUEST, 0, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW, SOURCE, (u32)DEST, SIZE, SndKeepSamplesDone);
#endif
    while (lbl_80375AC0 != 0) {
    }
#ifdef PORT_AURORA
    OSSetSaveRegion(DEST, OSPhysicalToCached(0x01200000));
#else
    OSSetSaveRegion(DEST, (void *)0x81200000);
#endif
  }
}
#pragma pop

#pragma push
#pragma force_active on
// the copy is done
void SndKeepSamplesDone(void) {
  lbl_80375AC0 = 0;
}

// how musyx frees and gets memory
#ifdef FEPOR_RUNTIME
void SndFree(void *BLOCK) {
  free(BLOCK);
}

void *SndAlloc(size_t SIZE) {
  return malloc(SIZE);
}
#else
void SndFree(u8 *BLOCK) {
  ArenaFree(BLOCK);
}

void SndAlloc(void *SIZE) {
  ArenaAlloc((s32)SIZE, "", 0);
}
#endif
#pragma pop

#pragma push
#pragma use_lmw_stmw on
// takes a group from the file of samples that is open
#ifdef FEPOR_RUNTIME
#define PUSH_FROM_DISC(BANK, GROUP) \
  push_bank_file(SOUND_DVD, SOUND_MANAGER.PROJECTS[BANK], GROUP, SOUND_MANAGER.DIRECTORIES[BANK], SOUND_MANAGER.POOLS[BANK])
#else
#define PUSH_FROM_DISC(BANK, GROUP) \
  PUSH_GROUP(SOUND_MANAGER.PROJECTS[BANK], GROUP, 0, SOUND_MANAGER.DIRECTORIES[BANK], SOUND_MANAGER.POOLS[BANK])
#ifdef PORT_AURORA
#define PUSH_GROUP sndPushGroup
#else
#define PUSH_GROUP (*(void (*)(void *, u8, s32, void *, void *))&sndPushGroup)
#endif
#endif

#pragma force_active on
// the sound thread: hands the groups that were asked for to musyx, one from each of the two queues in turn
void SndThread(void) {
  u8 GROUP;
  s32 REQUEST;
#ifndef FEPOR_RUNTIME
  u32 i;
#endif

  for (;;) {
#ifdef FEPOR_RUNTIME
    if (fepor_thread_cancelled()) {
      return;
    }
    REQUEST = fepor_audio_bank_front(GROUP_QUEUE);
#else
    REQUEST = GROUP_QUEUE[0];
#endif
    if (REQUEST != 0) {
      GROUP = REQUEST - 1;
#ifndef FEPOR_RUNTIME
      sndSetSampleDataUploadCallback(SndReadMagicSamples, SAMPLE_CHUNK);
#endif
      if (DVDOpen(SOUND_MANAGER.SAMPLES[SAMPLES_MAGIC], SOUND_DVD) != 0) {
        PUSH_FROM_DISC(SAMPLES_MAGIC, GROUP);
        SOUND_MANAGER.GROUPS[SAMPLES_MAGIC]++;
        DVDClose(SOUND_DVD);
      }
    }
#ifdef FEPOR_RUNTIME
    fepor_audio_bank_complete(GROUP_QUEUE, REQUEST);
    REQUEST = fepor_audio_bank_front(COMMON_GROUP_QUEUE);
#else
    for (i = 0; i < 15; i++) {
      GROUP_QUEUE[i] = GROUP_QUEUE[i + 1];
    }
    GROUP_QUEUE[i] = 0;
    REQUEST = COMMON_GROUP_QUEUE[0];
#endif
    if (REQUEST != 0) {
      GROUP = REQUEST - 1;
#ifndef FEPOR_RUNTIME
      sndSetSampleDataUploadCallback(SndReadEtcSamples, SAMPLE_CHUNK);
#endif
      if (DVDOpen(SOUND_MANAGER.SAMPLES[SAMPLES_ETC], SOUND_DVD) != 0) {
        PUSH_FROM_DISC(SAMPLES_ETC, GROUP);
        DVDClose(SOUND_DVD);
      }
    }
#ifdef FEPOR_RUNTIME
    fepor_audio_bank_complete(COMMON_GROUP_QUEUE, REQUEST);
#else
    for (i = 0; i < 15; i++) {
      COMMON_GROUP_QUEUE[i] = COMMON_GROUP_QUEUE[i + 1];
    }
    COMMON_GROUP_QUEUE[i] = 0;
#endif
    OSYieldThread();
  }
}
#pragma pop
