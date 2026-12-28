// a screen position built from two s16 values, passed by pointer or const reference to the ui placement calls.
// the name is part of mangled symbols elsewhere (Ctor8016A5D8's const Pos & constructor), so it stays Pos.
// units that build the ui constructors (ui_constructors.h) define their own aggregate Pos over CtorSize instead.
// needs c++ mode, so include it after #pragma cplusplus on
#ifndef GAME_POS_XY_H
#define GAME_POS_XY_H
struct Pos {
  s16 x;
  s16 y;
  Pos(s16 X, s16 Y) : x(X), y(Y) {}
};
#endif
