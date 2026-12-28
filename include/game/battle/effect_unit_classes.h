// shared Unit and Mgr for the 80110B38 translation unit. Unit's constructor is named
// __ct__4UnitFP3MgrRC3StrRC3Str3Vec3Vecl, so the unit needs one Unit, Mgr, Str and Vec class.
// include it after Vec and game/str.h
#ifndef GAME_EFFECT_UNIT_CLASSES_H
#define GAME_EFFECT_UNIT_CLASSES_H
// the host is in c++ before the pragma that gives mwcc its c++ view, so it takes the classes only once str and vec exist, as mwcc does
#if defined(__cplusplus) && defined(__MWERKS__)
struct Mgr;
struct Unit {
  u8 pad[0x40];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11(f32, f32, f32);
  u8 pad2[0xc8 - 0x44];
  Unit(Mgr *m, const Str &a, const Str &b, Vec p, Vec q, s32 r = 0);
};
struct Mgr {
  u8 pad[0x10];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5(Unit *);
};
#elif defined(__cplusplus)
#include "game/battle/battle_effect_record.h"
#include "game/widget/layout_record.h"
#endif
#endif
