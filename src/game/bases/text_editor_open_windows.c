#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/bases/bases_work.h"
#include "game/system/game_settings.h"
#pragma cplusplus on
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/menu/ui_constructors.h"
#include "game/map/mind_record.h"
#include "game/bases/bases_keyboard_window.h"
#include "game/bases/bases_help_window.h"
#include "game/bases/string_editor_windows.h"
#include "game/proto/bases_functions_apart.h"

// the windows take it by reference: 1
extern "C" {
extern const f32 lbl_80379908;
}
#define ONE lbl_80379908

#define WINDOW_LAYER 0x28
#define FADE_TICKS 4

#define HELD_WINDOW(ID) ((V8029C298 *)PROC->W.WINDOWS[ID])
#define TEXT_WINDOW ((Menu801D05F0 *)PROC->W.WINDOWS[EDITOR_WINDOW_TEXT])

// opens the four windows, the script waits for the last one
extern "C" void TextEditorOpenWindows(BasesStringEditorProc *PROC) {
  V802A25C0 *BACK;
  V8029C298 *WINDOW;

  lbl_802F99A8.MODE = 0xF;
  BACK = new V802A25C0(0x18, 0x80, 0x230, 0x118, WINDOW_LAYER + 10, ONE);
  BACK->ID = EDITOR_WINDOW_BACK;
  BACK->DRAW_FLAGS |= 0x10;
  BACK->MOVE_TICKS = FADE_TICKS;
  WindowAdd(BASES_LIST_OF(PROC), BACK);
  WINDOW = new Win801D2650(0x1D4, 0xAC, WINDOW_LAYER);
  PROC->W.WINDOWS[EDITOR_WINDOW_BUTTONS] = WINDOW;
  if (HELD_WINDOW(EDITOR_WINDOW_BUTTONS)) {
    HELD_WINDOW(EDITOR_WINDOW_BUTTONS)->REFERENCES++;
  }
  HELD_WINDOW(EDITOR_WINDOW_BUTTONS)->ID = EDITOR_WINDOW_BUTTONS;
  HELD_WINDOW(EDITOR_WINDOW_BUTTONS)->DRAW_FLAGS |= 0x10;
  HELD_WINDOW(EDITOR_WINDOW_BUTTONS)->MOVE_TICKS = FADE_TICKS;
  WindowAdd(BASES_LIST_OF(PROC), HELD_WINDOW(EDITOR_WINDOW_BUTTONS));
  PROC->W.WINDOWS[EDITOR_WINDOW_TEXT] = new Menu801D05F0(0x95, 0x6C, 0, TEXT_HEIGHT + 2 * TEXT_MARGIN_Y, WINDOW_LAYER, ONE);
  if (TEXT_WINDOW) {
    TEXT_WINDOW->REFERENCES++;
  }
  TEXT_WINDOW->ID = EDITOR_WINDOW_TEXT;
  TEXT_WINDOW->MOVE_TICKS = FADE_TICKS;
  TEXT_WINDOW->DRAW_FLAGS |= 0x10;
  TEXT_WINDOW->set_icon(PROC->W.ICON);
  EditorTextSet(TEXT_WINDOW, PROC->W.TEXT);
  WindowAdd(BASES_LIST_OF(PROC), TEXT_WINDOW);
  WINDOW = new Ctor801D00F4(0x24, 0x90, WINDOW_LAYER, 0);
  PROC->W.WINDOWS[EDITOR_WINDOW_KEYBOARD] = WINDOW;
  if (HELD_WINDOW(EDITOR_WINDOW_KEYBOARD)) {
    HELD_WINDOW(EDITOR_WINDOW_KEYBOARD)->REFERENCES++;
  }
  HELD_WINDOW(EDITOR_WINDOW_KEYBOARD)->ID = EDITOR_WINDOW_KEYBOARD;
  HELD_WINDOW(EDITOR_WINDOW_KEYBOARD)->DRAW_FLAGS |= 0x10;
  HELD_WINDOW(EDITOR_WINDOW_KEYBOARD)->MOVE_TICKS = FADE_TICKS;
  WindowAdd(BASES_LIST_OF(PROC), HELD_WINDOW(EDITOR_WINDOW_KEYBOARD));
  WindowRaise(BASES_LIST_OF(PROC), HELD_WINDOW(EDITOR_WINDOW_BUTTONS));
  WindowFadeIn(PROC, BACK, 0);
  WindowFadeIn(PROC, HELD_WINDOW(EDITOR_WINDOW_BUTTONS), 0);
  WindowFadeIn(PROC, TEXT_WINDOW, 0);
  WindowFadeIn((void *)PROC, (void *)HELD_WINDOW(EDITOR_WINDOW_KEYBOARD), (void *)1);
}
