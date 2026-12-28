#ifndef GAME_BONUS_EXP_WINDOW_H
#define GAME_BONUS_EXP_WINDOW_H
#ifdef __MWERKS__
#pragma push
#pragma cplusplus on
#endif
#ifdef __cplusplus
#include "game/menu/ui_constructors.h"
PORT_CPP_BEGIN
struct Ctor801C1AC4 : V8029C298 {
  virtual ~Ctor801C1AC4();
  virtual void V8();
#ifdef __MWERKS__
  virtual Pos__10 V9();
#else
  CtorSize selection_position() const {
    return client_position(CtorSize{(s16)((s16)(RIGHT - LEFT) >> 2), (s16)((s16)(BOTTOM - TOP) >> 1)});
  }
  void V7(BasesListProc *) override;
  void V4(BasesListProc *OWNER) override;
  void V5(BasesListProc *OWNER) override;
#endif
  s16 bonus() const { return EXP; }
  s16 EXP_LEFT, EXP;
  Unit802BB9C4 *UNIT;
  V8029F5E0 UP_ARROW, DOWN_ARROW;
  Ctor801C1AC4(s16 X, s16 Y, s16 LAYER);
};
PORT_CPP_END
PORT_LAYOUT(Ctor801C1AC4Layout, PORT_OFFSET(Ctor801C1AC4, EXP) == 0x3e &&
  PORT_OFFSET(Ctor801C1AC4, UNIT) == 0x40 && sizeof(Ctor801C1AC4) == 0x94)
#endif
typedef struct Ctor801C1AC4 Rec8017F164;
#ifdef __MWERKS__
#pragma pop
#endif
#endif
