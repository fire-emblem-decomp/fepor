// the windows of the screen on which the player enters a text (the name of a forged weapon): the text, the four buttons and the
// background. the keyboard is in bases_keyboard_window.h, the input of all in text_editor.c
#ifndef GAME_STRING_EDITOR_WINDOWS_H
#define GAME_STRING_EDITOR_WINDOWS_H
#include "game/bases/editor_window_names.h"
#ifdef __MWERKS__
#pragma push
#pragma cplusplus on
#endif
#ifdef __cplusplus
#include "game/menu/ui_constructors.h"
#include "game/pos_10.h"

// the buttons, BASES_WORD_SELECT to BASES_WORD_END. the first one goes to the keyboard
enum EditorButton {
  EDITOR_SELECT, EDITOR_DELETE, EDITOR_DEFAULT, EDITOR_END, EDITOR_BUTTONS,
};

// where the first button is, and from one to the next
#define EDITOR_BUTTON_X 5
#define EDITOR_BUTTON_Y 0xD
#define EDITOR_BUTTON_STEP 0x22

// the four buttons beside the keyboard
struct Win801D2650 : V8029C298 {
  Win801D2650(s16 X, s16 Y, s16 LAYER);
  virtual ~Win801D2650();
#ifndef __MWERKS__
  static void *operator new(PORT_SIZE_T SIZE) throw();
  static void operator delete(void *WINDOW) throw();
#endif
  virtual void V4(BasesListProc *OWNER);
  virtual void V5(BasesListProc *OWNER);
  virtual void V6();
  virtual void V7(BasesListProc *OWNER);
  virtual char *V8();  // the message of the help window
  virtual Pos__10 V9() const;  // where the help window points to
  virtual void V10(BasesListProc *OWNER);  // draws the frame
  s16 BUTTON;
  // the cursor as it is drawn, -1 before the first time
  Pt8014071C CURSOR;
  s16 selected_button() const { return BUTTON; }
};

PORT_LAYOUT(Win801D2650Layout, sizeof(Win801D2650) == 0x44 &&
  PORT_OFFSET(Win801D2650, BUTTON) == 0x3c && PORT_OFFSET(Win801D2650, CURSOR) == 0x3e)

// the background behind the other windows
struct V802A25C0 : V8029C298 {
  virtual ~V802A25C0();
  virtual void V4(BasesListProc *OWNER);
  V802A25C0(s16 X, s16 Y, s16 W, s16 H, s16 L, const f32 &SCALE) : V8029C298(X, Y, W, H, L, SCALE) {}
};

// the text, a cell for each letter
struct Menu801D05F0 : V8029C298 {
  virtual ~Menu801D05F0();
  virtual void V4(BasesListProc *OWNER);
  virtual void V5(BasesListProc *OWNER);
  virtual void V7(BasesListProc *OWNER);
  virtual void V8();  // lays the window out
  Char802A28F0 CHARS[TEXT_CELLS];
  // the letter with the cursor, and where that is drawn, -1 before the first time
  s16 CURSOR, CURSOR_X, CURSOR_Y;
  // the item icon before the text, 0 for none
  s32 ICON;
  Menu801D05F0(s16 X, s16 Y, s16 W, s16 H, s16 L, const f32 &ZERO) : V8029C298(X, Y, W, H, L, ZERO) {
    CURSOR = 0;
    CURSOR_X = -1;
    CURSOR_Y = -1;
    ICON = 0;
    V8();
  }
  void set_icon(s32 NUMBER) {
    ICON = NUMBER;
    V8();
  }
};

PORT_LAYOUT(Menu801D05F0Layout, sizeof(Menu801D05F0) == 0x7C &&
  PORT_OFFSET(Menu801D05F0, CHARS) == 0x3C && PORT_OFFSET(Menu801D05F0, CURSOR) == 0x70 &&
  PORT_OFFSET(Menu801D05F0, ICON) == 0x78)
#endif
#ifdef __MWERKS__
#pragma pop
#endif
#endif
