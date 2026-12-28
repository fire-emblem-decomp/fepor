// the 0x28-byte object embedded in windows, its vtable is __vt__9V8029F5E0 (V8029F5E0 in ui_constructors.h).
// this view lists the three slots the destroy code calls and keeps the rest as padding.
// include after a `#pragma cplusplus on`
#ifndef GAME_VOBJ28_H
#define GAME_VOBJ28_H
#ifdef __cplusplus
struct VObj28 {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  u8 pad[0x24];
};
#endif
#endif
