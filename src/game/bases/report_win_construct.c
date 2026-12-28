#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/bases/bases_report_window.h"

// the windows and the arrows take them by reference
extern "C" {
extern const f32 lbl_80379A18;
extern const f32 lbl_80379A1C;
}
#define ONE lbl_80379A18
#define ZERO lbl_80379A1C

Ctor801D6884::Ctor801D6884(s32 X, s32 Y, s32 LAYER)
  : V8029C298(X, Y, 0x1E0, 0x100, LAYER, ONE), TEXT_X(0x20), TEXT_Y(8), SCROLL(0), SLIDE(ZERO), UP_ARROW(2, ONE, ZERO),
    DOWN_ARROW(3, ONE, ZERO) {
  V8();
}

#ifndef __MWERKS__
#include "game/game_new.h"

void *Ctor801D6884::operator new(PORT_SIZE_T SIZE) throw() {
  return __nw__FUl((u32)SIZE);
}

void Ctor801D6884::operator delete(void *OBJECT) throw() {
  __dl__FPv(OBJECT);
}

Ctor801D6884::~Ctor801D6884() {}
#endif
