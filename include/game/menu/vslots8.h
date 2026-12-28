// an interface of eight virtual slots, slot 7 takes an int (address-based name), the item the menu rows call
// back through a member pointer. include after a `#pragma cplusplus on`
#ifndef GAME_VSLOTS8_H
#define GAME_VSLOTS8_H
#ifdef __cplusplus
struct VSlots8 {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7(s32 arg);
};

// a pointer to the int-taking slot and the argument, applied to each item by for_each style walks
typedef void (VSlots8::*ItemFn)(s32);

struct Binder {
  ItemFn fn;
  s32 arg;
  Binder(ItemFn f, s32 a) : fn(f), arg(a) {}
  void operator()(VSlots8 *it) const { (it->*fn)(arg); }
};
#endif
#endif
