#ifndef GAME_WINDOW_SCROLLBAR_H
#define GAME_WINDOW_SCROLLBAR_H
#include "game/menu/ui_constructors.h"

#ifdef __MWERKS__
struct V8029B8E8 : V8029F5E0 {
  virtual ~V8029B8E8();
  V8029B8E8(s32 INDEX, const f32 &ZERO, const f32 &ONE) : V8029F5E0(INDEX, ZERO, ONE) {
    JUMPS = 0;
  }
};
struct V8029B91C : V8029C298 {
  virtual ~V8029B91C();
  s16 TOTAL, VISIBLE, SCROLL;
  void set(s16 T, s16 V, s16 S) { TOTAL = T; VISIBLE = V; SCROLL = S; }
  s32 ORIENTATION, STYLE;
  V8029B8E8 FIRST, LAST;
  V8029B91C(s32 FLAG, s32 X, s32 Y, s32 W, s32 H, s32 L);
};
#else
struct V8029B91C : V8029C298 {
  V8029B91C(s32 ORIENTATION, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
  virtual ~V8029B91C();

  s16 TOTAL;
  s16 VISIBLE;
  s16 SCROLL;
  s32 ORIENTATION;
  s32 STYLE;
  V8029F5E0 FIRST;
  V8029F5E0 LAST;
};
#endif

#ifndef __MWERKS__
struct WindowScrollBar : V8029B91C {
  static void *operator new(PORT_SIZE_T SIZE) throw();
  static void operator delete(void *OBJECT) throw();

  WindowScrollBar(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s16 LAYER, s32 STYLE);
  virtual void V4(BasesListProc *OWNER);
  void set_range(s16 TOTAL, s16 VISIBLE, s16 OFFSET);
  void move(s16 OFFSET);
};

void remove_window_scrollbar(V8029C270 &WINDOW, WindowScrollBar *BAR);
WindowScrollBar *replace_window_scrollbar(V8029C270 &WINDOW, WindowScrollBar *OLD, s16 X, s16 HEIGHT, s32 STYLE);
#endif
#endif
