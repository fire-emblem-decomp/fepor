// an 8-bit RGBA colour, four bytes. the colour globals at 0x80375530 are in map_light_colors.h
#ifndef GAME_RGBA8_H
#define GAME_RGBA8_H
typedef struct Rgba8 {
  u8 r;
  u8 g;
  u8 b;
  u8 a;
} Rgba8;
#endif
