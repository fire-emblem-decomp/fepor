// the event object passed as the last two arguments of the ui handler callbacks (handler(void *self, Obj *a, Obj *b)),
// the source widget it came from and the owner object whose slot 0x3C holds the font class. the handlers read a position pair,
// the source pointer and a result code from the event. placeholder names, the real classes are not recovered.
// c++ mode sees the source as a class with the string getter in slot 4, c mode keeps it a void pointer
#ifndef GAME_UI_EVENT_H
#define GAME_UI_EVENT_H

#ifdef __cplusplus
struct UiEvent;
struct UiSrc {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual char *v4(UiEvent *);
};
#endif

typedef struct UiEvent {
  u8 pad0[0x30];
  s16 x;
  s16 y;
#ifdef __cplusplus
  UiSrc *f34;
#else
  void *f34;
#endif
  u8 f38;
  u8 f39;
  s16 f3A;
} UiEvent;

// each file defines its own view of the font class behind f3C
typedef struct UiOwner {
  u8 pad[0x3C];
  struct Font *f3C;
} UiOwner;
#endif
