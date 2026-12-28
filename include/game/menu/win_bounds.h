// the edges and the client area of a window (Win8029C298 has the rest), for the slot 8 functions that set the client
// area
#ifndef GAME_WIN_BOUNDS_H
#define GAME_WIN_BOUNDS_H

typedef struct WinBounds {
  u8 pad[0xa];
  s16 LEFT;
  s16 TOP;
  s16 RIGHT;
  s16 BOTTOM;
  s16 CLIENT_LEFT;
  s16 CLIENT_TOP;
  s16 CLIENT_RIGHT;
  s16 CLIENT_BOTTOM;
} WinBounds;

// the same object seen as a c++ class, include after a `#pragma cplusplus on`
#ifdef __cplusplus
struct WinBox {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  u8 PAD[6];
  s16 LEFT;
  s16 TOP;
  s16 RIGHT;
  s16 BOTTOM;
};
#endif

#endif
