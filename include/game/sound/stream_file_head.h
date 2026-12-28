#ifndef GAME_STREAM_FILE_HEAD_H
#define GAME_STREAM_FILE_HEAD_H

// the header at the start of a sound stream file (.stm), read by SndStreamHeadRead. the words stay
// big-endian as the disc has them, read through PORT_RD32 and PORT_RD16. the two blocks hold the
// ADPCM coefficients of the left and right channel (address-based name)
// what KIND says: samples as they are, with the head in 0x40 bytes, or as adpcm, with it in 0x100
typedef enum StreamFileKind { STREAM_FILE_PCM, STREAM_FILE_1, STREAM_FILE_ADPCM } StreamFileKind;

typedef struct SndFileHead800B0468 {
  u8 KIND;
  u8 pad1;
  PORT_BE16(u16) FREQUENCY;
  PORT_BE32(s32) SIDES;
  PORT_BE32(u32) END;
  PORT_BE32(s32) LOOP;
  PORT_BE32(u32) LEFT_SIZE;
  PORT_BE32(u32) RIGHT_SIZE;
  PORT_BE32(s32) LEFT_LOOP;
  PORT_BE32(s32) RIGHT_LOOP;
  u8 pad20[0x5C - 0x20];
  u8 LEFT_ADPCM[0x20];
  u8 pad7C[0xBC - 0x7C];
  u8 RIGHT_ADPCM[0x20];
} SndFileHead800B0468;

PORT_LAYOUT(SndFileHead800B0468Layout, sizeof(SndFileHead800B0468) == 0xDC &&
  PORT_OFFSET(SndFileHead800B0468, RIGHT_LOOP) == 0x1C && PORT_OFFSET(SndFileHead800B0468, RIGHT_ADPCM) == 0xBC)

#endif
