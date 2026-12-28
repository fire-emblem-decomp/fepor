// the scroll bar beside a window, WindowScrollBar of window_scrollbar.h with the types ScrollBarDraw needs. c++ mode only
#ifndef GAME_WINDOW_SCROLL_BAR_PARTS_H
#define GAME_WINDOW_SCROLL_BAR_PARTS_H

// an arrow, V8029F5E0 of ui_constructors.h
struct ScrollArrow8013FBAC {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(s32 DRAW_FLAGS);  // draws it
  void *OWNER;
  s32 INDEX;
  // there is more on its side
  u8 ACTIVE;
  u8 FLAG;
  u8 PAD0E[6];
  s16 TICK;
  s16 DELAY;
  f32 X18;
  f32 X1C;
  u8 COLOR[4];
  f32 SCALE;
};

struct ScrollBar8013FBAC {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32 OWNER);  // moves the 2d matrix to it
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual s16 v9();  // its length
  u8 PAD4[0xE];
  s16 CLIENT_LEFT;
  s16 CLIENT_TOP;
  s16 CLIENT_RIGHT;
  s16 CLIENT_BOTTOM;
  u8 PAD1A[0x1A];
  s32 DRAW_FLAGS;
  u8 PAD38[4];
  // the rows there are, how many show, and the first of those
  s16 TOTAL;
  s16 VISIBLE;
  s16 SCROLL;
  u8 PAD42[2];
  s32 ORIENTATION;
  s32 STYLE;
  ScrollArrow8013FBAC FIRST;
  ScrollArrow8013FBAC LAST;
};

#endif
