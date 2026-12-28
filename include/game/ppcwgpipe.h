// gx write-gather pipe at 0xCC008000. each file defines GXWGFifo as a volatile pointer view of it
#ifndef GAME_PPCWGPIPE_H
#define GAME_PPCWGPIPE_H
#ifdef PORT_GAME_SDK
typedef union {
  u8 u8;
  s16 s16;
  u16 u16;
  s32 s32;
  u32 u32;
  f32 f32;
} PPCWGPipe;
#endif
#endif
