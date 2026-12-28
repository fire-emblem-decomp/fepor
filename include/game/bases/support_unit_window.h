#ifndef GAME_SUPPORT_UNIT_WINDOW_H
#define GAME_SUPPORT_UNIT_WINDOW_H

#ifndef __MWERKS__
#include "game/bases/roster_window.h"

struct SupportUnitWindow : Ctor8016A5D8 {
  SupportUnitWindow(s32 X, s32 Y, s32 HEIGHT, s32 LAYER);
  void V4(BasesListProc *CONTEXT) override;
  void V5(BasesListProc *CONTEXT) override;
  void V8() override;
  s16 visible_rows() const override;
  CtorSize position() const;
  bool eligible(Unit802BB9C4 *UNIT) const;
};
#endif

#endif

// select and read the unit of a model menu window. mwcc reads this from its c++ regions, where the class is declared
#if defined(__cplusplus) && !defined(GAME_SUPPORT_UNIT_WINDOW_CPP_H)
#define GAME_SUPPORT_UNIT_WINDOW_CPP_H
struct Unit802BB9C4;
struct Ctor8016A5D8;
extern "C" Unit802BB9C4 *RosterSelectedUnit(const Ctor8016A5D8 *WINDOW);
extern "C" void RosterSelectUnit(Ctor8016A5D8 *WINDOW, const Unit802BB9C4 *UNIT);

template<class Owner>
inline Ctor8016A5D8 *model_menu_window(void *PROCESS, unsigned SLOT) {
  // owner views the process work area where the menu pointer was stored
  return static_cast<Ctor8016A5D8 *>(static_cast<Owner *>(PROCESS)->W.WINDOWS[SLOT]);
}
#endif
