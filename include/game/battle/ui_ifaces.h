// slot-only views of ui objects that several files call through (address-based placeholders, the real
// classes are not recovered). UiMgr, UiScene and UiSub sit behind a 0x10 byte header, UiCam behind 0x40, the actors of a
// battle scene have the same slots.
// include after a `#pragma cplusplus on`
#ifndef GAME_UI_IFACES_H
#define GAME_UI_IFACES_H
#ifdef __cplusplus
struct UiMgr {
  u8 pad[0x10];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5(void *);
  virtual void v6(char *, char *);
};

struct UiScene {
  u8 pad[0x10];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5(void *p);
};

struct UiCam {
  u8 pad[0x40];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void setPos(f32 x, f32 y, f32 z);
  virtual void v8();
  virtual void setRot(f32 x, f32 y, f32 z);
  virtual void v10();
  virtual void setScale(f32 x, f32 y, f32 z);
};

struct UiSub {
  u8 pad[0x10];
  virtual void v0();
  virtual void v1(s32);
};
#endif
#endif
