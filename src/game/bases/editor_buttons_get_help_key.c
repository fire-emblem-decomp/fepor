#include "m2c/m2c_prelude.h"
#include "game/bases/editor_button_help_keys.h"
#pragma cplusplus on
#include "game/bases/string_editor_windows.h"

// the message of the help window for the chosen button. V8 of the class
extern "C" char *EditorButtonsGetHelpKey(Win801D2650 *WINDOW) {
  return EDITOR_BUTTON_HELP_KEYS[WINDOW->BUTTON];
}

#ifndef __MWERKS__
char *Win801D2650::V8() { return EditorButtonsGetHelpKey(this); }
#endif
