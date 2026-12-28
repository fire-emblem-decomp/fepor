// the s16 point (x, y) the ui layout virtuals return by value: a trivial default constructor and a copy constructor
// that moves it as one word. Pos in pos_xy.h is the same four bytes with a two argument constructor.
// needs c++ mode, so include it after #pragma cplusplus on
#ifndef GAME_PT_COPY_H
#define GAME_PT_COPY_H
struct PtCopy {
  s16 x, y;
  PtCopy() {}
  PtCopy(const PtCopy &o) { *(s32 *)this = *(const s32 *)&o; }
};
#endif
