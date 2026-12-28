// the ui layout point returned by value from the window virtuals: two s16 coordinates that are also read as one word.
// the empty constructor makes it a class type that is returned through a hidden pointer. needs c++ mode, so include it
// after #pragma cplusplus on
#ifndef GAME_PT_WORD_H
#define GAME_PT_WORD_H
union Pt {
  s16 v[2];
  u32 w;
  Pt() {}
  Pt(s16 X, s16 Y) { v[0] = X; v[1] = Y; }
};
#endif
