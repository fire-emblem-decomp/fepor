#include "m2c/m2c_prelude.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/proto/sound_manager.h"
#pragma cplusplus on
#include "game/bases/string_editor_windows.h"
extern "C" {
#ifdef __MWERKS__
extern char lbl_80287D18[];
#define SOUND_MOVE (lbl_80287D18 + 0x2C)
#else
#define SOUND_MOVE "SFX_SYS_CURSOR_WINDOW_MOVE1"
#endif

// while an event plays the pad belongs to its script
static inline u8 is_event_running(void) {
  u8 TAKEN = 0;
  if ((lbl_803753B0 & EVENT_SUSPENDED) && !(lbl_803753B0 & EVENT_PLAYER_PAD)) {
    TAKEN = 1;
  }
  return TAKEN;
}

static inline s16 selected_button(const Win801D2650 *WINDOW) { return WINDOW->BUTTON; }

#pragma push
#pragma opt_propagation off
// up and down go from button to button, a press goes on at the other end. V6 of the class
void EditorButtonsMove(Win801D2650 *WINDOW) {
  s16 BUTTON = selected_button(WINDOW);
  s32 REPEATED;
  Pad802F9918 *CONTROLLER;
  s32 HELD;
  s32 OLD;
  s32 PRESSED;
  if (is_event_running()) {
    return;
  }
  OLD = WINDOW->BUTTON;
  CONTROLLER = PLAYER_PAD;
  REPEATED = CONTROLLER->trig;
  HELD = CONTROLLER->held;
  PRESSED = HELD & (CONTROLLER->prev ^ HELD);
  if (REPEATED & PAD_ANY_UP) {
    if (BUTTON == 0) {
      if (REPEATED == PRESSED) {
        WINDOW->BUTTON = EDITOR_BUTTONS - 1;
      }
    } else {
      WINDOW->BUTTON = OLD - 1;
    }
  } else if (REPEATED & PAD_ANY_DOWN) {
    if (BUTTON == EDITOR_BUTTONS - 1) {
      if (REPEATED == PRESSED) {
        WINDOW->BUTTON = 0;
      }
    } else {
      WINDOW->BUTTON = OLD + 1;
    }
  }
  if (OLD != WINDOW->BUTTON) {
    SFXPlay(SOUND_MOVE, 100);
  }
}
#pragma pop
}

#ifndef __MWERKS__
void Win801D2650::V6() { EditorButtonsMove(this); }
#endif
