// the scroll arrow object (0x58 bytes, allocated by operator new and initialised by SideArrowConstruct, texture window/arrow.tpl).
// the list scroll bar holds two of them. the first 0x30 bytes are not read by the arrow code
#ifndef GAME_SCROLL_ARROW_RECORD_H
#define GAME_SCROLL_ARROW_RECORD_H

typedef struct Arrow80057BE4 {
  u8 PAD0[0x30];
  struct ResFixHdr *TEXTURE;
  // half as large
  u8 SMALL;
  u8 PAD35[3];
  f32 X;
  f32 Y;
  f32 Z;
  // which way it points, a STEP value
  s32 SIDE;
  // it blinks once in PERIOD ticks, twice as fast for the KICK ticks after a press
  s32 TICK;
  s32 KICK;
  s32 PERIOD;
  // a press also pushes it away from its place for a moment
  u8 JUMPS;
  u8 SHOWN;
  u8 PAD56[2];
} Arrow80057BE4;

PORT_LAYOUT(Arrow80057BE4SizeCheck,
  (sizeof(Arrow80057BE4) == 0x58 && PORT_OFFSET(Arrow80057BE4, X) == 0x38 &&
  PORT_OFFSET(Arrow80057BE4, JUMPS) == 0x54))

#endif
