#ifndef GAME_GPU_COUNTS_H
#define GAME_GPU_COUNTS_H

// the counters of the gpu. it counts two things at a time, so every frame reads the next pair of the two lists (lbl_80293F78
// and lbl_80293FAC), which end with -1
typedef struct Metrics8031C888 {
  u32 COUNTS0[16];
  u32 COUNTS1[16];
  s16 INDEX0;
  s16 INDEX1;
  // the pixels that went in and out of the depth test above and below the texture stage, those that were cleared, and the clocks
  // of the copy to memory
  u32 PIXELS[6];
  void *FIFO_START;
  void *FIFO_START_BEFORE;
  void *FIFO_END;
} Metrics8031C888;

PORT_C_BEGIN
extern Metrics8031C888 GPU_COUNTS;
PORT_C_END
#endif
