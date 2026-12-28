// the times of a frame, for the bars and numbers of the debug menu. all in ticks of the console's clock
#ifndef GAME_FRAME_TIMES_H
#define GAME_FRAME_TIMES_H

typedef struct {
  // when the frame began
  u32 START;
  // the game itself, drawing the 3d scene and the 2d layer. AFTER_2D measures nothing in this version
  u32 GAME;
  u32 DRAW_3D;
  u32 DRAW_2D;
  u32 AFTER_2D;
  // the whole frame, and until the gpu was done with it
  u32 TOTAL;
  u32 GPU_DONE;
  u32 MOVIE;
  u32 t20;
  // for whoever wants to measure something, nothing writes them but the reset
  u32 USER[8];
  u32 pad44[8];
  u32 USER_COUNT[4];
  u8 pad74[0x40];
  void *FIFO_WRITE;
  // the 2d layer: the time its queue took, its primitives and states, and the bytes they used
  u32 QUEUE_TIME;
  s16 PRIMITIVES;
  s16 STATES;
  s32 QUEUE_BYTES;
  u8 c4;
  u8 padC5[3];
} Perf8031C7C0;

PORT_C_BEGIN
extern Perf8031C7C0 FRAME_TIMES;
PORT_C_END

#endif
