// an s16 point (x, y) with a default and a two argument constructor. the ui placement code builds one inline for a
// `const Pos &` argument of the Ctor8016A5D8 constructor, which is called by its C name here, so the class is a stand-in
// for the real Pos (pos_xy.h, which cannot be included next to the aggregate Pos of ui_constructors.h).
// needs c++ mode, so include it after #pragma cplusplus on
#ifndef GAME_PT_CTOR_H
#define GAME_PT_CTOR_H
struct PtCtor {
  s16 x, y;
  PtCtor() {}
  PtCtor(s16 a, s16 b) { x = a; y = b; }
};
#endif
