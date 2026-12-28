// the s16 point (x, y) that the education windows return by value from their V9 slot (address-based name). the copy
// moves it as one word and the empty constructor makes it a class type, so it is returned through a hidden pointer.
// needs c++ mode, so include it after #pragma cplusplus on
#ifndef GAME_POS_10_H
#define GAME_POS_10_H
#include "game/menu/window_point.h"
struct Pos__10 {
  s16 x;
  s16 y;
  Pos__10() {}
  Pos__10(s16 a, s16 b) { x = a; y = b; }
  Pos__10(const Pt8014071C &o) { *(u32 *)this = *(const u32 *)&o; }
  Pos__10(const Pos__10 &o) { *(u32 *)this = *(const u32 *)&o; }
  Pos__10 &operator=(const Pt8014071C &o) { *(u32 *)this = *(const u32 *)&o; return *this; }
  Pos__10 &operator=(const Pos__10 &o) { *(u32 *)this = *(const u32 *)&o; return *this; }
};
#endif
