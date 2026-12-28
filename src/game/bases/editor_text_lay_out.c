#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/bases/string_editor_windows.h"
#include "game/proto/editor_text.h"

#define SCREEN_WIDTH 0x200

static inline s16 width(Menu801D05F0 *WINDOW) {
  return WINDOW->RIGHT - WINDOW->LEFT;
}

static inline s16 height(Menu801D05F0 *WINDOW) {
  return WINDOW->BOTTOM - WINDOW->TOP;
}

static inline void move_to(Menu801D05F0 *WINDOW, s16 X, s16 Y) {
  s16 WIDTH = width(WINDOW);
  WINDOW->RIGHT = X + WIDTH;
  WINDOW->LEFT = X;
  WINDOW->BOTTOM = Y + height(WINDOW);
}

static inline void set_client_area(Menu801D05F0 *WINDOW, s16 LEFT, s16 TOP, s16 RIGHT, s16 BOTTOM) {
  WINDOW->CLIENT_LEFT = LEFT;
  WINDOW->CLIENT_TOP = TOP;
  WINDOW->CLIENT_RIGHT = RIGHT;
  WINDOW->CLIENT_BOTTOM = BOTTOM;
}

// makes the text window wide enough for its letters and the icon, and puts it in the middle. V8 of its class
extern "C" void EditorTextLayOut(Menu801D05F0 *WINDOW) {
  s32 WIDTH;

  WIDTH = TEXT_LETTERS * TEXT_LETTER_WIDTH + 2 * TEXT_MARGIN_X;
  if (WINDOW->ICON != 0) {
    WIDTH = TEXT_LETTERS * TEXT_LETTER_WIDTH + TEXT_ICON_WIDTH + 2 * TEXT_MARGIN_X;
  }
  WINDOW->RIGHT = WINDOW->LEFT + WIDTH;
  set_client_area(WINDOW, TEXT_MARGIN_X, TEXT_MARGIN_Y, width(WINDOW) - TEXT_MARGIN_X, height(WINDOW) - TEXT_MARGIN_Y);
  move_to(WINDOW, (SCREEN_WIDTH - width(WINDOW)) >> 1, WINDOW->TOP);
}

#ifndef __MWERKS__
void Menu801D05F0::V8() { EditorTextLayOut(this); }
#endif
