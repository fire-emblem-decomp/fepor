#include "m2c/m2c_prelude.h"
#include "game/debug/menu_grid.h"
#include "game/proto/debug_functions.h"
#pragma cplusplus on
#include "game/debug/effect_window.h"
#include "game/proto/debug_functions.h"
#ifndef __MWERKS__
#include "game/widget/list_box_record.h"
#endif

// the buttons go to the window, and to its list too
#ifdef __MWERKS__
// a widget as the window sees it
struct ListInput {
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
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void input(s32 HELD, s32 PRESSED, s32 REPEAT);
};
extern "C" {

void EffectWinInput(u8 *OBJECT, s32 HELD, s32 PRESSED, s32 REPEAT) {
  ToolWinInput((struct Menu800D7AA0 *)OBJECT, HELD, PRESSED, REPEAT);
  ((ListInput *)((G80375E50 *)OBJECT)->LIST)->input(HELD, PRESSED, REPEAT);
}
}
#else
extern "C" void EffectWinInput(u8 *OBJECT, s32 HELD, s32 PRESSED, s32 REPEAT) {
  static_cast<G80375E50 *>(static_cast<void *>(OBJECT))->v1(HELD, PRESSED, REPEAT);
}
#endif
