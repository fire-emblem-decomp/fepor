// the seven-byte vertical copy filter that the movie.c and video.c units build before calling GXSetCopyFilter:
// the constant template is copied as a word, a halfword and a byte, then the weights are written through BYTES
#ifndef GAME_VFILTER7_H
#define GAME_VFILTER7_H
typedef union VFilter7 {
  u8 BYTES[7];
  struct { u32 WORD; u16 HALF; u8 BYTE; } PARTS;
} VFilter7;
#endif
