#ifndef GAME_BASES_KEYBOARD_WINDOW_H
#define GAME_BASES_KEYBOARD_WINDOW_H
#include "game/menu/ui_constructors.h"
#include "game/pos_10.h"

// the cursor as it is drawn, -1 before the first time
struct Pt801D00F4 : Pt8014071C {
  Pt801D00F4(s16 A, s16 B) {
    X = A;
    Y = B;
  }
};

// the keyboard on which the player enters a text, a table of keys (KEYBOARD_KEYS). it is taller than the window and scrolls
struct Ctor801D00F4 : V8029C298 {
  virtual ~Ctor801D00F4();
#ifndef __MWERKS__
  void V4(BasesListProc *OWNER) override;
  void V5(BasesListProc *OWNER) override;
  void V6() override;
  void V7(BasesListProc *) override;
#endif
  virtual void V8();  // takes the size from the table and lays the window out
  // the size of a key
  virtual s16 V9() const;
  virtual s16 V10() const;
  virtual s16 V11() const;  // the first row shown
  virtual s16 V12() const;  // how many rows are shown
  virtual s16 V13() const;  // how many columns there are
  virtual s16 V14() const;  // how many rows there are
  virtual char *V15();  // the message of the help window
  virtual Pos__10 V16() const;  // where the help window points to
  virtual void V17(BasesListProc *OWNER);  // draws the frame, which is none here
  // which table of keys, there is only 0
  s32 KEY_SET;
  s16 ROWS, SHOWN_ROWS, COLUMNS, TOP_ROW;
  // the key the cursor is on
  s16 COLUMN, ROW;
  Pt801D00F4 CURSOR;
  // the content on the screen, the keys are cut off there
  Pt8014071C CLIP_START, CLIP_END;
  // the pixels a slide still has to go, below 0 for one upwards
  f32 SLIDE;
  V8029F5E0 UP_ARROW, DOWN_ARROW;
  Ctor801D00F4(s16 X, s16 Y, s16 LAYER, s32 KEYS);
};

PORT_LAYOUT(Ctor801D00F4Layout, sizeof(Ctor801D00F4) == 0xAC &&
  PORT_OFFSET(Ctor801D00F4, KEY_SET) == 0x3C && PORT_OFFSET(Ctor801D00F4, ROWS) == 0x40 &&
  PORT_OFFSET(Ctor801D00F4, TOP_ROW) == 0x46 && PORT_OFFSET(Ctor801D00F4, COLUMN) == 0x48 &&
  PORT_OFFSET(Ctor801D00F4, ROW) == 0x4A && PORT_OFFSET(Ctor801D00F4, CURSOR) == 0x4C &&
  PORT_OFFSET(Ctor801D00F4, SLIDE) == 0x58 &&
  PORT_OFFSET(Ctor801D00F4, UP_ARROW) == 0x5C && PORT_OFFSET(Ctor801D00F4, DOWN_ARROW) == 0x84)
PORT_LAYOUT(Ctor801D00F4ClipLayout, PORT_OFFSET(Ctor801D00F4, CLIP_START) == 0x50 && PORT_OFFSET(Ctor801D00F4, CLIP_END) == 0x54)

#ifndef __MWERKS__
PORT_C_ENTRY void KeyboardWinUpdate(Ctor801D00F4 *WINDOW);
#endif

#endif
