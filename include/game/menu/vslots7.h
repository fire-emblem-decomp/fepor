// an interface of seven virtual slots (address-based name), used by wrappers that only call slot 6.
// the real class is not recovered. include after a `#pragma cplusplus on`
#ifndef GAME_VSLOTS7_H
#define GAME_VSLOTS7_H
#ifdef __cplusplus
struct VSlots7 {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
};
#endif
#endif
