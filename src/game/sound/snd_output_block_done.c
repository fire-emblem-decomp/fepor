#include "m2c/m2c_prelude.h"
#include "game/proto/sound_functions.h"
#include "game/sound/snd_mgr.h"
#ifdef PORT_AURORA
#include "game/port_audio.h"
#endif
#ifdef PORT_GAME_SDK
void DCFlushRange(void *, u32);
#endif

static inline s16 *output_block(void) {
  return SOUND_MANAGER.OUTPUT_BLOCKS[SOUND_MANAGER.OUTPUT_BLOCK];
}

// runs for each block of sound that goes to the output, after musyx's own function for it. it keeps the last 4096 samples of one of the
// two channels, which nothing reads
void SndOutputBlockDone(void) {
  s16 *FROM;
  s32 COUNT;
  u8 *BYTES;
  s16 *TO;

  if (SOUND_MANAGER.DMA_CALLBACK != NULL) {
    SOUND_MANAGER.DMA_CALLBACK();
  }
#ifdef PORT_AURORA
  // the right channel, which comes first in the console's pairs and second in the host's
  FROM = (s16 *)fepor_ai_dma_buffer() + 1;
  COUNT = SOUND_MANAGER.DMA_SIZE / (2 * sizeof(s16));
#else
  DCFlushRange(SOUND_MANAGER.DMA_DATA, SOUND_MANAGER.DMA_SIZE);
  BYTES = SOUND_MANAGER.DMA_DATA;
  COUNT = SOUND_MANAGER.DMA_SIZE;
  FROM = SOUND_MANAGER.DMA_COPY;
  TO = FROM;
  while (COUNT != 0) {
    *TO = (BYTES[0] << 8) | BYTES[1];
    COUNT -= 2;
    BYTES += 2;
    TO++;
  }
  COUNT = SOUND_MANAGER.DMA_SIZE >> 1;
#endif
  TO = output_block();
  TO += SOUND_MANAGER.OUTPUT_PLACE;
  while (COUNT != 0) {
    *TO = *FROM;
    FROM += 2;
    TO++;
    if (++SOUND_MANAGER.OUTPUT_PLACE >= 0x400) {
      SOUND_MANAGER.OUTPUT_PLACE = 0;
      if (++SOUND_MANAGER.OUTPUT_BLOCK >= 4) {
        SOUND_MANAGER.OUTPUT_BLOCK = 0;
      }
      TO = output_block();
    }
#ifdef PORT_AURORA
    COUNT--;
#else
    COUNT -= 2;
#endif
  }
}
