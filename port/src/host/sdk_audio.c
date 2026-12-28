#include <stdarg.h>
#include <dolphin/ai.h>
#include <dolphin/ar.h>
#include <dolphin/arq.h>
#include <dolphin/os.h>
#include <SDL3/SDL_audio.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_mutex.h>
#include <SDL3/SDL_timer.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "game/port_audio.h"
#include "game/port_clock.h"
#include "game/port_options.h"
#include "game/port_runtime.h"

// hw_pc_output.c, the mixer's own lock
bool salPCTryIrq(void);
void hwEnableIrq(void);

// adapted from dusklight src/dusk/stubs.cpp
static AIDCallback DMA_CALLBACK;
static void *DMA_BUFFER;
static u32 DMA_LENGTH;
static SDL_AudioStream *STREAM;
static FILE *GAP_LOG;
static bool AUDIO_INITIALIZED;
// guards the dma state and the output stages. SDL's audio thread only ever tries it
static SDL_Mutex *DMA_LOCK;
static Uint64 NEXT_DMA;
static const SDL_AudioSpec FORMAT = {SDL_AUDIO_S16LE, 2, 32000};
// a wav recording of what the mixer produced (--audio-dump) or, for the tests, of what the output was handed
// (FEPOR_AUDIO_OUT_DUMP)
typedef struct {
  FILE *FILE_;
  u32 BYTES;
  bool FAILED;
} Wav;
static Wav DUMP;
static Wav OUT_DUMP;

// test runs (FEPOR_WINDOW=background) start muted, normal play has sound. FEPOR_MUTE=1 or 0 forces either
static bool audio_muted(void) {
  const char *MUTE = getenv("FEPOR_MUTE");
  if (MUTE && *MUTE) {
    return strcmp(MUTE, "0") != 0;
  }
  const char *WINDOW_MODE = getenv("FEPOR_WINDOW");
  return WINDOW_MODE && strcmp(WINDOW_MODE, "background") == 0;
}

static void wav_u32(Wav *W, u32 VALUE) {
  const u8 BYTES[4] = {VALUE, VALUE >> 8, VALUE >> 16, VALUE >> 24};
  if (fwrite(BYTES, 1, sizeof(BYTES), W->FILE_) != sizeof(BYTES)) {
    W->FAILED = true;
  }
}

static void wav_text(Wav *W, const char *TEXT) {
  if (fwrite(TEXT, 1, 4, W->FILE_) != 4) {
    W->FAILED = true;
  }
}

static int wav_open(Wav *W, const char *PATH) {
  W->FILE_ = fopen(PATH, "wb");
  if (!W->FILE_) {
    return 0;
  }
  W->BYTES = 0;
  W->FAILED = false;
  wav_text(W, "RIFF");
  wav_u32(W, 0);
  wav_text(W, "WAVE");
  wav_text(W, "fmt ");
  wav_u32(W, 16);
  wav_u32(W, 1 | (2 << 16));
  wav_u32(W, FORMAT.freq);
  wav_u32(W, FORMAT.freq * 2 * sizeof(s16));
  wav_u32(W, (16 << 16) | (2 * sizeof(s16)));
  wav_text(W, "data");
  wav_u32(W, 0);
  return !W->FAILED;
}

static void wav_write(Wav *W, const void *DATA, u32 LENGTH) {
  if (!W->FILE_ || W->FAILED) {
    return;
  }
  if (LENGTH > UINT32_MAX - 36 - W->BYTES || fwrite(DATA, 1, LENGTH, W->FILE_) != LENGTH) {
    W->FAILED = true;
  } else {
    W->BYTES += LENGTH;
  }
}

static void wav_close(Wav *W, const char *WHAT) {
  if (!W->FILE_) {
    return;
  }
  if (fseek(W->FILE_, 4, SEEK_SET) == 0) {
    wav_u32(W, 36 + W->BYTES);
  } else {
    W->FAILED = true;
  }
  if (fseek(W->FILE_, 40, SEEK_SET) == 0) {
    wav_u32(W, W->BYTES);
  } else {
    W->FAILED = true;
  }
  if (fclose(W->FILE_) != 0 || W->FAILED) {
    fprintf(stderr, "fepor: %s write failed\n", WHAT);
  }
  W->FILE_ = NULL;
}

int fepor_audio_open_dump(const char *PATH) {
  const char *OUT_PATH = getenv("FEPOR_AUDIO_OUT_DUMP");
  if (OUT_PATH && *OUT_PATH && !wav_open(&OUT_DUMP, OUT_PATH)) {
    return 0;
  }
  return wav_open(&DUMP, PATH);
}

unsigned long long fepor_audio_dump_frames(void) {
  return DUMP.BYTES / (FORMAT.channels * sizeof(s16));
}

void AIInit(u8 *STACK) {
  (void)STACK;
}

void AIInitDMA(uintptr_t ADDRESS, u32 LENGTH) {
  DMA_BUFFER = (void *)ADDRESS;
  DMA_LENGTH = LENGTH;
}

AIDCallback AIRegisterDMACallback(AIDCallback CALLBACK) {
  AIDCallback PREVIOUS = DMA_CALLBACK;
  DMA_CALLBACK = CALLBACK;
  return PREVIOUS;
}

// a fast run plays no sound out loud. the DMA callback still runs for every block, so the mixer, the sequencer and the
// movie's audio clock advance exactly as they do at speed 1, and --audio-dump still records every block
static bool audio_silent(void) {
  return fepor_speed_fast();
}

// game time in nanoseconds: the tick clock while the game clock is ticked, else the real clock
static Uint64 dma_clock(void) {
  return fepor_game_ns();
}

static void SDLCALL device_pull(void *USER, SDL_AudioStream *FROM, int MISSING, int TOTAL);

void AIStartDMA(void) {
  if (!DMA_LOCK) {
    DMA_LOCK = SDL_CreateMutex();
  }
  if (audio_silent()) {
    NEXT_DMA = dma_clock();
    return;
  }
  if (!AUDIO_INITIALIZED && SDL_InitSubSystem(SDL_INIT_AUDIO)) {
    AUDIO_INITIALIZED = true;
    STREAM = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &FORMAT, NULL, NULL);
    if (STREAM) {
      // the gain only scales what reaches the speakers, so the dma clock and --audio-dump are unchanged
      if (audio_muted()) {
        SDL_SetAudioStreamGain(STREAM, 0.0f);
      }
      const char *GAP_PATH = getenv("FEPOR_AUDIO_GAPS");
      if (GAP_PATH && *GAP_PATH) {
        GAP_LOG = fopen(GAP_PATH, "w");
      }
      SDL_SetAudioStreamGetCallback(STREAM, device_pull, NULL);
      SDL_ResumeAudioStreamDevice(STREAM);
    }
  }
  if (!STREAM) {
    fprintf(stderr, "fepor: audio output unavailable: %s\n", SDL_GetError());
  }
  NEXT_DMA = dma_clock();
}

void AIStopDMA(void) {
  NEXT_DMA = 0;
}

void *fepor_ai_dma_buffer(void) {
  return DMA_BUFFER;
}

// audio.master_volume is a gain on the block the output is handed, and the mixer's own
// recording (--audio-dump) is never scaled. the gain moves toward its target over this many sample frames, so a change
// takes two blocks at most and starts at the target, so there is no ramp at boot
#define FADE_FRAMES 320
static float MASTER_GAIN = 1.0f;
static bool MASTER_STARTED;
static s16 *MASTER_BUFFER;
static u32 MASTER_CAPACITY;
static unsigned int MASTER_BLOCKS;
static unsigned int MASTER_SCALED;

// the gain of a mixer voice group (0 music, 1 effects) in 1/32768, read by the mixer once per cycle
int fepor_audio_group_gain(int GROUP) {
  const int PERCENT = fepor_option_int(GROUP ? FEPOR_OPT_AUDIO_SFX_VOLUME : FEPOR_OPT_AUDIO_MUSIC_VOLUME);
  return PERCENT * 0x8000 / 100;
}

void fepor_audio_volume_stats(FeporAudioVolumeStats *STATS) {
  memset(STATS, 0, sizeof(*STATS));
  STATS->MASTER_BLOCKS = MASTER_BLOCKS;
  STATS->MASTER_SCALED = MASTER_SCALED;
  STATS->MASTER_MILLI = (int)(MASTER_GAIN * 1000.0f + 0.5f);
  STATS->TEST_APPLIED = fepor_options_test_audio_applied();
  fepor_musyx_mix_stats(STATS);
}

// BLOCK is what the output would be handed. the mixer still holds it, so a copy is scaled
static const void *master_output_block(const void *BLOCK) {
  const float TARGET = (float)fepor_option_int(FEPOR_OPT_AUDIO_MASTER_VOLUME) / 100.0f;
  if (!MASTER_STARTED) {
    MASTER_GAIN = TARGET;
    MASTER_STARTED = true;
  }
  MASTER_BLOCKS++;
  if (MASTER_GAIN == TARGET && TARGET == 1.0f) {
    return BLOCK;
  }
  if (MASTER_CAPACITY < DMA_LENGTH) {
    s16 *GROWN = (s16 *)realloc(MASTER_BUFFER, DMA_LENGTH);
    if (!GROWN) {
      return BLOCK;
    }
    MASTER_BUFFER = GROWN;
    MASTER_CAPACITY = DMA_LENGTH;
  }
  const s16 *IN = (const s16 *)BLOCK;
  const u32 FRAMES = DMA_LENGTH / (FORMAT.channels * sizeof(s16));
  const float STEP = 1.0f / FADE_FRAMES;
  for (u32 i = 0; i < FRAMES; i++) {
    if (MASTER_GAIN < TARGET) {
      MASTER_GAIN = MASTER_GAIN + STEP > TARGET ? TARGET : MASTER_GAIN + STEP;
    } else if (MASTER_GAIN > TARGET) {
      MASTER_GAIN = MASTER_GAIN - STEP < TARGET ? TARGET : MASTER_GAIN - STEP;
    }
    for (u32 c = 0; c < FORMAT.channels; c++) {
      MASTER_BUFFER[i * FORMAT.channels + c] = (s16)((float)IN[i * FORMAT.channels + c] * MASTER_GAIN);
    }
  }
  MASTER_SCALED++;
  return MASTER_BUFFER;
}

// a pause of the game stops the mixer, and the last sample it made would stay as a click. so the block it has ready, which
// joins what is queued, goes out once more with a fade to silence, and the first blocks after the pause fade in. the block itself
// stays ready, so the game's sound goes on with the very sample it stopped at
static float HOLD_GAIN = 1.0f;
static s16 *HOLD_BUFFER;
static u32 HOLD_CAPACITY;

static bool hold_buffer(void) {
  if (HOLD_CAPACITY < DMA_LENGTH) {
    s16 *GROWN = (s16 *)realloc(HOLD_BUFFER, DMA_LENGTH);
    if (!GROWN) {
      return false;
    }
    HOLD_BUFFER = GROWN;
    HOLD_CAPACITY = DMA_LENGTH;
  }
  return true;
}

static const void *hold_output_block(const void *BLOCK) {
  if (HOLD_GAIN == 1.0f || !hold_buffer()) {
    HOLD_GAIN = 1.0f;
    return BLOCK;
  }
  const s16 *IN = (const s16 *)BLOCK;
  for (u32 i = 0; i < DMA_LENGTH / sizeof(s16); i++) {
    HOLD_BUFFER[i] = (s16)((float)IN[i] * HOLD_GAIN);
    if (i % FORMAT.channels == FORMAT.channels - 1u) {
      HOLD_GAIN = SDL_min(1.0f, HOLD_GAIN + 1.0f / FADE_FRAMES);
    }
  }
  return HOLD_BUFFER;
}

// the output keeps a small stock of sound, so the device has something to play while a frame takes long. the window thread
// makes the blocks of every retrace and holds the stock at QUEUE_BASE. when it is late and the stock runs down, SDL's audio
// thread makes the blocks in its place, as the dma interrupt of the GameCube goes on whatever the game is doing. a run on
// FEPOR_SPEED makes its blocks at the retrace only, so they depend on the tick count alone
#define BYTES_PER_MS (32 * 2 * 2)
#define QUEUE_BASE (30 * BYTES_PER_MS)
#define QUEUE_LOW (15 * BYTES_PER_MS)
#define QUEUE_HIGH (50 * BYTES_PER_MS)
#define QUEUE_LIMIT (130 * BYTES_PER_MS)
// how much the audio thread makes without a retrace in between. the game refills its music streams from its own threads, and
// a stream that gets no more data repeats its last piece after about two seconds
#define LATE_LIMIT (1500 * BYTES_PER_MS)
static u32 LATE_BYTES;
// what the device asked for and did not get, for the log line at the end, the state dump and FEPOR_AUDIO_GAPS=<file>, which gets a
// line per block and per pull
static FeporAudioGapStats GAP;
static u32 GAP_NOW;
static bool AUDIBLE;

void fepor_audio_gap_stats(FeporAudioGapStats *STATS) {
  if (DMA_LOCK) {
    SDL_LockMutex(DMA_LOCK);
  }
  *STATS = GAP;
  if (DMA_LOCK) {
    SDL_UnlockMutex(DMA_LOCK);
  }
}

static Uint64 block_ns(void) {
  return (Uint64)DMA_LENGTH * SDL_NS_PER_SECOND / (FORMAT.freq * FORMAT.channels * sizeof(s16));
}

// hands the block in the dma buffer to the output and has the game make the next one. the caller holds DMA_LOCK
static void play_block(const char *WHO) {
  const void *OUT = hold_output_block(master_output_block(DMA_BUFFER));
  const bool QUEUED = audio_silent() ||
    (STREAM && SDL_GetAudioStreamQueued(STREAM) < QUEUE_LIMIT && SDL_PutAudioStreamData(STREAM, OUT, DMA_LENGTH));
  AUDIBLE = QUEUED && !audio_silent();
  if (GAP_LOG) {
    fprintf(GAP_LOG, "%s\t%llu\t%d\t%llu\t%d\n", WHO, (unsigned long long)SDL_GetTicksNS(),
            STREAM ? SDL_GetAudioStreamQueued(STREAM) : 0, fepor_tick_count(), QUEUED);
  }
  if (QUEUED) {
    wav_write(&DUMP, DMA_BUFFER, DMA_LENGTH);
    if (OUT_DUMP.FILE_) {
      wav_write(&OUT_DUMP, OUT, DMA_LENGTH);
    }
  } else {
    GAP.REFUSED++;
  }
  NEXT_DMA += block_ns();
  if (DMA_CALLBACK) {
    DMA_CALLBACK();
  }
}

// FEPOR_TEST_AUDIO_NO_STOCK=1 feeds the output from the retrace alone, as before ui1
static bool no_stock(void) {
  static int OFF = -1;
  if (OFF < 0) {
    const char *VALUE = getenv("FEPOR_TEST_AUDIO_NO_STOCK");
    OFF = VALUE && VALUE[0] == '1';
  }
  return OFF != 0;
}

// the output is kept stocked, but not on FEPOR_SPEED
static bool stocked(void) {
  return STREAM && !no_stock() && !fepor_speed_enabled();
}

// the movie player's callback, which lets interrupts in while it mixes, so it has to stay on the window thread
extern void THPAudioCallback(void);

// makes up to BYTES of sound on the audio thread. the game's callback runs with the interrupts off, as it does on the GameCube,
// and with the mixer's lock. both are only tried, a thread that holds one may be waiting for the other
static void play_late(int BYTES) {
  if (!stocked() || fepor_clock_held() || DMA_CALLBACK == THPAudioCallback) {
    return;
  }
  while (BYTES > 0 && NEXT_DMA && DMA_BUFFER && DMA_LENGTH && LATE_BYTES < LATE_LIMIT) {
    if (!fepor_try_interrupts_off()) {
      GAP.LATE_BUSY++;
      return;
    }
    const bool MIXER = salPCTryIrq();
    if (MIXER) {
      play_block("late");
      hwEnableIrq();
      GAP.LATE_BLOCKS++;
      LATE_BYTES += DMA_LENGTH;
      BYTES -= (int)DMA_LENGTH;
    } else {
      GAP.LATE_BUSY++;
    }
    OSRestoreInterrupts(TRUE);
    if (!MIXER) {
      return;
    }
  }
}

// SDL's audio thread is about to take TOTAL bytes and lacks MISSING of them
static void SDLCALL device_pull(void *USER, SDL_AudioStream *FROM, int MISSING, int TOTAL) {
  static int UNCOUNTED;
  (void)USER;
  const int BEFORE = SDL_GetAudioStreamQueued(FROM);
  if (!SDL_TryLockMutex(DMA_LOCK)) {
    // the window thread is making blocks right now
    UNCOUNTED += MISSING > 0 ? MISSING : 0;
    return;
  }
  if (AUDIBLE && BEFORE - TOTAL < QUEUE_LOW) {
    play_late(QUEUE_LOW - (BEFORE - TOTAL));
    MISSING -= SDL_GetAudioStreamQueued(FROM) - BEFORE;
  }
  if (GAP_LOG) {
    fprintf(GAP_LOG, "pull\t%llu\t%d\t%d\t%d\n", (unsigned long long)SDL_GetTicksNS(), BEFORE, TOTAL, MISSING);
  }
  MISSING = (MISSING > 0 ? MISSING : 0) + UNCOUNTED;
  UNCOUNTED = 0;
  if (!AUDIBLE || MISSING <= 0 || fepor_clock_held()) {
    GAP_NOW = 0;
  } else {
    if (GAP_NOW == 0) {
      GAP.COUNT++;
    }
    GAP_NOW += MISSING;
    GAP.TOTAL_US += (unsigned long long)MISSING * 1000 / BYTES_PER_MS;
    const unsigned int GAP_US = (unsigned int)((unsigned long long)GAP_NOW * 1000 / BYTES_PER_MS);
    if (GAP_US > GAP.LONGEST_US) {
      GAP.LONGEST_US = GAP_US;
    }
  }
  SDL_UnlockMutex(DMA_LOCK);
}

void fepor_audio_retrace(void) {
  fepor_options_test_audio_tick(fepor_tick_count());
  if (!DMA_LOCK) {
    return;
  }
  SDL_LockMutex(DMA_LOCK);
  LATE_BYTES = 0;
  if (NEXT_DMA && DMA_BUFFER && DMA_LENGTH) {
    const Uint64 NOW = dma_clock();
    if (NOW > NEXT_DMA && NOW - NEXT_DMA > SDL_NS_PER_SECOND / 10) {
      NEXT_DMA = NOW;
    }
    if (stocked()) {
      // the blocks made late can be ahead of the clock
      if (NEXT_DMA > NOW + block_ns()) {
        NEXT_DMA = NOW + block_ns();
      }
      // an empty queue is filled at once, any other distance from the base is made up a block per retrace
      const int LEVEL = SDL_GetAudioStreamQueued(STREAM);
      Uint64 EARLIER = 0;
      if (LEVEL < (int)DMA_LENGTH) {
        EARLIER = block_ns() * (QUEUE_BASE / DMA_LENGTH);
      } else if (LEVEL < QUEUE_BASE - (int)DMA_LENGTH) {
        EARLIER = block_ns();
      } else if (LEVEL > QUEUE_HIGH) {
        NEXT_DMA += block_ns();
      }
      // 0 means no dma, and the clock starts near it
      NEXT_DMA -= SDL_min(EARLIER, NEXT_DMA - 1);
    }
    while (NEXT_DMA && NEXT_DMA <= NOW && DMA_BUFFER && DMA_LENGTH) {
      play_block("put");
    }
  }
  SDL_UnlockMutex(DMA_LOCK);
}

void fepor_audio_hold(int ON) {
  if (!DMA_LOCK || !ON) {
    return;
  }
  SDL_LockMutex(DMA_LOCK);
  if (AUDIBLE && STREAM && DMA_BUFFER && DMA_LENGTH && hold_buffer()) {
    const s16 *IN = (const s16 *)DMA_BUFFER;
    const u32 SAMPLES = DMA_LENGTH / sizeof(s16);
    for (u32 i = 0; i < SAMPLES; i++) {
      HOLD_BUFFER[i] = (s16)((float)IN[i] * MASTER_GAIN * (float)(SAMPLES - i) / (float)SAMPLES);
    }
    SDL_PutAudioStreamData(STREAM, HOLD_BUFFER, DMA_LENGTH);
    SDL_FlushAudioStream(STREAM);
    wav_write(&OUT_DUMP, HOLD_BUFFER, DMA_LENGTH);
    HOLD_GAIN = 0.0f;
  }
  SDL_UnlockMutex(DMA_LOCK);
}

void fepor_audio_shutdown(void) {
  if (DMA_LOCK) {
    SDL_LockMutex(DMA_LOCK);
  }
  AIStopDMA();
  AUDIBLE = false;
  if (DMA_LOCK) {
    SDL_UnlockMutex(DMA_LOCK);
  }
  wav_close(&DUMP, "audio dump");
  wav_close(&OUT_DUMP, "audio output dump");
  free(MASTER_BUFFER);
  MASTER_BUFFER = NULL;
  MASTER_CAPACITY = 0;
  if (STREAM) {
    SDL_DestroyAudioStream(STREAM);
    STREAM = NULL;
    printf("fepor: audio gaps %u longest %.1f ms total %.1f ms, %u blocks made late, %u tries busy, %u blocks refused\n",
           GAP.COUNT, GAP.LONGEST_US / 1000.0, GAP.TOTAL_US / 1000.0, GAP.LATE_BLOCKS, GAP.LATE_BUSY, GAP.REFUSED);
  }
  if (GAP_LOG) {
    fclose(GAP_LOG);
    GAP_LOG = NULL;
  }
  if (AUDIO_INITIALIZED) {
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
    AUDIO_INITIALIZED = false;
  }
}

u32 AIGetDSPSampleRate(void) {
  return AI_SAMPLERATE_32KHZ;
}

u32 AIGetDMAStartAddr(void) {
  const uintptr_t MEM1 = (uintptr_t)OSPhysicalToCached(0);
  const uintptr_t ADDRESS = (uintptr_t)DMA_BUFFER;
  if (ADDRESS >= MEM1 && ADDRESS - MEM1 < OSGetPhysicalMemSize()) {
    return (u32)(ADDRESS - MEM1);
  }
  return 0;
}

u32 AIGetDMALength(void) {
  return DMA_LENGTH;
}

u32 ARGetBaseAddress(void) {
  // aurora lib/dolphin/ar.cpp starts its aram stack here
  return 0x4000;
}

BOOL ARQCheckInit(void) {
  return ARCheckInit();
}

void ARQFlushQueue(void) {
  // aurora completes each request during arqpostrequest
}
