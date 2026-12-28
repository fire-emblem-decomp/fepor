#ifndef GAME_ITEM_GRID_WINDOW_H
#define GAME_ITEM_GRID_WINDOW_H
#include "game/menu/ui_constructors.h"

// a window with a grid of texts and a cursor, two columns unless its owner changes that. the families, the weapons and the stats of
// the forge are such windows
struct V8029B814 : V8029C298 {
  virtual ~V8029B814();
  virtual s32 V8_80135E20();  // the help text of the cell
#ifdef __MWERKS__
  virtual void V9_80135A54(const void *SOURCE);
#else
  virtual CtorSize V9_80135A54() const;  // where the help window points to
#endif
  virtual s16 V10_8029B844() const = 0;  // how many cells there are
  virtual void V11_80135A00(s16 X, s16 Y, s16 W, s16 H, u8 PULSES);  // draws the panel behind a cell
  virtual void V12_80135988(BasesListProc *OWNER);  // draws the frame
#ifndef __MWERKS__
  void V5(BasesListProc *OWNER) override;
  void V7(BasesListProc *OWNER) override;
#endif
  // draws its cursor, and its frame
  u8 SHOW_CURSOR, SHOW_FRAME;
  // the cell the cursor is on
  s16 SELECTED;
  // the cursor as it is drawn, -1 before the first time
  s16 CURSOR_X, CURSOR_Y;
  s16 COLUMNS, ROW_HEIGHT;
  s16 MARGIN_X, MARGIN_Y;
  V8029B814(s32 X, s32 Y, s32 W, s32 H, s32 LAYER);
  void setInner(s16 DX, s16 DY, s16 WW, s16 HH) { CLIENT_LEFT = DX; CLIENT_TOP = DY; CLIENT_RIGHT = WW; CLIENT_BOTTOM = HH; }
};

#endif
