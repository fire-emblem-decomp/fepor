// the ref-counted window base: a virtual destructor (slot 0, called through delete when the count reaches zero), the count at 4
// and the s16 geometry that starts at 8. same shape as V80299D84 plus the geometry, kept standalone because deriving from
// V80299D84 makes the compiler emit an extra weak destructor. needs c++ mode, so include it after #pragma cplusplus on
#ifndef GAME_REFWIN_H
#define GAME_REFWIN_H

struct RefWin {
  virtual ~RefWin();
  s32 ref;
  s16 pad8;
  s16 fA;
  s16 fC;
};

#endif
