#ifndef GAME_FORGE_COLOR_WINDOW_H
#define GAME_FORGE_COLOR_WINDOW_H

#include "game/menu/ui_constructors.h"

// the ROW the hand is in: the bar with the eight colours, and the two buttons below it
enum ForgeColorRow {
  FORGE_COLOR_PALETTE,
  // back to the weapon's own
  FORGE_COLOR_NONE,
  FORGE_COLOR_END
};
#define FORGE_COLOR_COUNT 8

// the window of the forge for the colour of the weapon. COLOR is -1 as long as none is picked
struct V802A16C4 : V8029C298 {
  virtual ~V802A16C4();
  virtual void V8();
#ifndef __MWERKS__
  void V4(BasesListProc *) override;
  void V6() override;
  void V7(BasesListProc *) override;
  void V5(BasesListProc *CONTEXT) override;
  CtorSize help_position() const;
#endif
  u8 SHOW_CURSOR;
  s16 ROW, COLOR, CURSOR_X, CURSOR_Y;
  V802A16C4() : V8029C298(0x260, 0x108, 0x108, 0x78, 0x1F4, lbl_80379480) {
    SHOW_CURSOR = 1;
    ROW = FORGE_COLOR_END;
    COLOR = -1;
    CURSOR_X = -1;
    CURSOR_Y = -1;
    V8();
  }
};

PORT_LAYOUT(ForgePaletteFields, PORT_OFFSET(V802A16C4, SHOW_CURSOR) == 0x3C &&
  PORT_OFFSET(V802A16C4, ROW) == 0x3E && PORT_OFFSET(V802A16C4, COLOR) == 0x40 &&
  PORT_OFFSET(V802A16C4, CURSOR_X) == 0x42 && PORT_OFFSET(V802A16C4, CURSOR_Y) == 0x44)

#endif
