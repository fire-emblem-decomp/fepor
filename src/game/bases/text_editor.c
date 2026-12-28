#include "m2c/m2c_prelude.h"
#include "game/bases/bases_work.h"
#include "game/system/pad_record.h"
#include "game/map/mind_record.h"
#include "game/menu/help_window_record.h"
#include "game/system/game_flags.h"
#include "game/proto/proc.h"
#include "game/proto/sound_manager.h"
#include "game/proto/help_window.h"
#include "game/proto/tex_db.h"
#include "game/system/game_settings.h"
#pragma cplusplus on
#include "game/bases/bases_help_window.h"
#include "game/bases/bases_keyboard_window.h"
#include "game/bases/string_editor_windows.h"
#include "game/menu/window_client_position.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/bases_functions_apart.h"
#include "game/proto/window_find.h"
#include "game/proto/keyboard.h"
#include "game/proto/editor_text.h"

// the input of the screen where the player enters a text. the script waits in one loop while the buttons have the pad and in
// another while the keyboard has it, and a ProcWake goes from one to the other

#ifdef __MWERKS__
extern "C" char lbl_80287C88[];
#define SOUND_SELECT (lbl_80287C88 + 0x1E)
#define SOUND_CANCEL (lbl_80287C88 + 0x2E)
#else
#define SOUND_SELECT "SFX_SYS_SELECT1"
#define SOUND_CANCEL "SFX_SYS_CANCEL1"
#endif

// the label of the script that closes the screen
#define SCRIPT_CLOSE 5

#define HELP_IS_OPEN ((u8)HelpIsOpen(&lbl_8033AD68))

#pragma force_active on
#pragma use_lmw_stmw on
extern "C" {
// a point in the client area of FROM as one in the client area of TO, in place
static inline Pt8014071C *move_point(V8029C298 *TO, const V8029C298 *FROM, Pt8014071C *POINT) {
#ifdef __MWERKS__
  WindowToScreen(window_record(FROM), POINT, POINT);
  return ScreenToWindow(TO, POINT, POINT);
#else
  const CtorSize ON_SCREEN = FROM->client_position(CtorSize{POINT->X, POINT->Y});
  const CtorSize CORNER = TO->client_position(CtorSize{0, 0});
  POINT->X = ON_SCREEN.x - CORNER.x;
  POINT->Y = ON_SCREEN.y - CORNER.y;
  return POINT;
#endif
}

// the cursor goes from the keyboard to the buttons, which draw it first where it was
#define CURSOR_TO_BUTTONS(BUTTONS, KEYBOARD) { \
  Pt8014071C POINT = (KEYBOARD)->CURSOR; \
  Pt8014071C *THERE = move_point(BUTTONS, KEYBOARD, &POINT); \
  (BUTTONS)->CURSOR.X = THERE->X; \
  (BUTTONS)->CURSOR.Y = THERE->Y; \
}

// the pad while the keyboard has it
void TextEditorKeyboardInput(BasesStringEditorProc *PROC) {
  u32 PRESSED;
  u32 HELD;
  Win801D2650 *BUTTONS;
  Menu801D05F0 *TEXT;
  Ctor801D00F4 *KEYBOARD;
  char *KEY;

  BUTTONS = (Win801D2650 *)WindowFind(BASES_LIST_OF(PROC), EDITOR_WINDOW_BUTTONS, 0);
  TEXT = (Menu801D05F0 *)WindowFind(BASES_LIST_OF(PROC), EDITOR_WINDOW_TEXT, 0);
  KEYBOARD = (Ctor801D00F4 *)WindowFind(BASES_LIST_OF(PROC), EDITOR_WINDOW_KEYBOARD, 0);
  KEY = KeyboardWinGetKey(KEYBOARD);
  WindowsInput(BASES_LIST_OF(PROC));
  if (KEY != KeyboardWinGetKey(KEYBOARD)) {
    KEY = KeyboardWinGetKey(KEYBOARD);
    if (HELP_IS_OPEN) {
      Pos__10 POINT;
      POINT = KEYBOARD->V16();
      HelpGoToText(&lbl_8033AD68, (u8 *)KEYBOARD->V15(), POINT.x, POINT.y);
    }
  }
  HELD = PLAYER_PAD->held;
  PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
  if ((PRESSED & PAD_KEY_A) && !HELP_IS_OPEN) {
    EditorTextPut(TEXT, (const u8 *)KEY);
    EditorTextMoveRight(TEXT, 0);
    SFXPlay(SOUND_SELECT, 100);
    return;
  }
  if ((PRESSED & (PAD_C_LEFT | PAD_KEY_L)) && !HELP_IS_OPEN) {
    EditorTextMoveLeft(TEXT, 0);
    return;
  }
  if ((PRESSED & (PAD_C_RIGHT | PAD_KEY_R)) && !HELP_IS_OPEN) {
    EditorTextMoveRight(TEXT, 0);
    return;
  }
  // start goes back to the buttons with the last one chosen, b to the one that opened the keyboard
  if ((PRESSED & PAD_KEY_START) && !HELP_IS_OPEN) {
    BUTTONS->BUTTON = EDITOR_END;
    CURSOR_TO_BUTTONS(BUTTONS, KEYBOARD)
    ProcWake(PROC_OF(PROC));
    SFXPlay(SOUND_SELECT, 100);
    return;
  }
  if ((PRESSED & PAD_KEY_Y) && !HELP_IS_OPEN) {
    Pos__10 POINT;
    POINT = KEYBOARD->V16();
    HelpOpenText(&lbl_8033AD68, PROC_OF(PROC), (u8 *)KEYBOARD->V15(), POINT.x, POINT.y);
    lbl_8033AD68.FLAGS |= lbl_803770D4;
    return;
  }
  if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && HELP_IS_OPEN) {
    HelpClose(&lbl_8033AD68);
    return;
  }
  if ((PRESSED & PAD_KEY_B) && !HELP_IS_OPEN) {
    CURSOR_TO_BUTTONS(BUTTONS, KEYBOARD)
    ProcWake(PROC_OF(PROC));
    SFXPlay(SOUND_CANCEL, 100);
  }
}

// the cursor goes from the buttons to the keyboard, which draws it first where it was, and the keyboard gets the pad
void TextEditorGoToKeyboard(BasesStringEditorProc *PROC) {
  Win801D2650 *BUTTONS = (Win801D2650 *)WindowFind(BASES_LIST_OF(PROC), EDITOR_WINDOW_BUTTONS, 0);
  Ctor801D00F4 *KEYBOARD = (Ctor801D00F4 *)WindowFind(BASES_LIST_OF(PROC), EDITOR_WINDOW_KEYBOARD, 0);
  Pt8014071C POINT = BUTTONS->CURSOR;
  Pt8014071C *THERE = move_point(KEYBOARD, BUTTONS, &POINT);
  KEYBOARD->CURSOR.X = THERE->X;
  KEYBOARD->CURSOR.Y = THERE->Y;
  WindowRaise(BASES_LIST_OF(PROC), WindowFind(BASES_LIST_OF(PROC), EDITOR_WINDOW_KEYBOARD, 0));
}

// while an event plays the pad belongs to its script
static inline u8 is_event_running(void) {
  u8 TAKEN = 0;
  if ((lbl_803753B0 & EVENT_SUSPENDED) && !(lbl_803753B0 & EVENT_PLAYER_PAD)) {
    TAKEN = 1;
  }
  return TAKEN;
}

// the pad while the buttons have it
void TextEditorButtonsInput(BasesStringEditorProc *PROC) {
  u32 PRESSED;
  Win801D2650 *BUTTONS;
  s16 OLD_BUTTON;
  V8029C298 *KEYBOARD;
  u32 HELD;
  Menu801D05F0 *TEXT;

  BUTTONS = static_cast<Win801D2650 *>(WindowFind(BASES_LIST_OF(PROC), EDITOR_WINDOW_BUTTONS, 0));
  TEXT = static_cast<Menu801D05F0 *>(WindowFind(BASES_LIST_OF(PROC), EDITOR_WINDOW_TEXT, 0));
  KEYBOARD = WindowFind(BASES_LIST_OF(PROC), EDITOR_WINDOW_KEYBOARD, 0);
  OLD_BUTTON = BUTTONS->selected_button();
  BUTTONS->V7(BASES_LIST_OF(PROC));
  TEXT->V7(BASES_LIST_OF(PROC));
  if (OLD_BUTTON != BUTTONS->selected_button()) {
    if (HELP_IS_OPEN) {
      Pos__10 POINT;
      POINT = BUTTONS->V9();
      HelpGoToText(&lbl_8033AD68, (u8 *)BUTTONS->V8(), POINT.x, POINT.y);
    } else if (EditorButtonsGetKeyboard(BUTTONS) >= 0 && KEYBOARD != PROC->W.WINDOWS[EDITOR_WINDOW_KEYBOARD + EditorButtonsGetKeyboard(BUTTONS)]) {
      // a button could have a keyboard of its own, there is only the one
      if (KEYBOARD) {
        WindowFadeOut(PROC, KEYBOARD, NULL);
      }
      WindowAdd(BASES_LIST_OF(PROC), static_cast<V8029C298 *>(PROC->W.WINDOWS[EDITOR_WINDOW_KEYBOARD + EditorButtonsGetKeyboard(BUTTONS)]));
      WindowFadeIn(PROC, PROC->W.WINDOWS[EDITOR_WINDOW_KEYBOARD + EditorButtonsGetKeyboard(BUTTONS)], reinterpret_cast<void *>(1));
      WindowRaise(BASES_LIST_OF(PROC), BUTTONS);
    }
  }
  if (is_event_running()) {
    return;
  }
  HELD = PLAYER_PAD->held;
  PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
  if ((PRESSED & PAD_KEY_A) && !HELP_IS_OPEN) {
    if (EditorButtonsGetKeyboard(BUTTONS) >= 0) {
      ProcWake(PROC_OF(PROC));
    } else {
      switch (BUTTONS->BUTTON) {
      case EDITOR_DELETE:
        EditorTextErase(TEXT);
        break;
      case EDITOR_DEFAULT:
        EditorTextSet(TEXT, StrChars(&PROC->W.DEFAULT));
        break;
      case EDITOR_END:
        EditorTextGet(TEXT, PROC->W.TEXT);
        ProcGoto(PROC_OF(PROC), SCRIPT_CLOSE);
        break;
      }
    }
    SFXPlay(SOUND_SELECT, 100);
    return;
  }
  if ((PRESSED & PAD_KEY_START) && !HELP_IS_OPEN) {
    BUTTONS->BUTTON = EDITOR_END;
    SFXPlay(SOUND_SELECT, 100);
    return;
  }
  if ((PRESSED & PAD_KEY_Y) && !HELP_IS_OPEN) {
    Pos__10 POINT;
    POINT = BUTTONS->V9();
    HelpOpenText(&lbl_8033AD68, PROC_OF(PROC), (u8 *)BUTTONS->V8(), POINT.x, POINT.y);
    lbl_8033AD68.FLAGS |= lbl_803770D4;
    return;
  }
  if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && HELP_IS_OPEN) {
    HelpClose(&lbl_8033AD68);
    return;
  }
  // b leaves without the new text
  if ((PRESSED & PAD_KEY_B) && !HELP_IS_OPEN) {
    lbl_802F99A8.MODE = 0;
    ProcGoto(PROC_OF(PROC), SCRIPT_CLOSE);
    SFXPlay(SOUND_CANCEL, 100);
  }
}
}
#pragma force_active off
