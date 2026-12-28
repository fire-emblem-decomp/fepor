// 32-bit rectangle in corner form (x0, y0, x1, y1), the 16-bit one is Rect16 in rect16.h
#ifndef GAME_RECT32_H
#define GAME_RECT32_H

typedef struct Rect32 {
  s32 x0;
  s32 y0;
  s32 x1;
  s32 y1;
} Rect32;

#endif
