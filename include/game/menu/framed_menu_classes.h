// the font window setup classes V8029C13C and V8029BDD0 (out-of-line constructor) over V8028E500.
// the float member reads its initial value from lbl_80378A50. include after a `#pragma cplusplus on`
#ifndef GAME_FRAMED_MENU_CLASSES_H
#define GAME_FRAMED_MENU_CLASSES_H
#include "game/menu/framed_menu_record.h"

#include "game/menu/prompt_menu_base.h"
#ifdef __cplusplus
extern "C" { extern const f32 lbl_80378A50; }
struct V8029C13C : V8028E500 {
  virtual ~V8029C13C();
  s16 f8, fA, fC, fE, f10, f12, f14, f16;
  f32 f18;
  s16 f1C, f1E;
  V8029C13C(s32 x) : V8028E500(x) {
    f8 = 0x80; fA = 0x9C; fC = 0x160; fE = 0x88;
    f10 = 0; f12 = 0; f14 = 0; f16 = 0;
    f18 = lbl_80378A50;
    f1C = 0x20; f1E = 4;
  }
};
struct V8029BDD0 : V8029C13C {
  virtual ~V8029BDD0();
  s32 f20;
  u8 f24;
  V8029BDD0(s32 x);
};
#endif
#endif
