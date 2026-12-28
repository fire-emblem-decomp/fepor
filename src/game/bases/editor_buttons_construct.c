#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/bases/string_editor_windows.h"

extern "C" {
// the window takes it by reference: 1
extern const f32 lbl_80379918;
}
#define ONE lbl_80379918

// the four buttons beside the keyboard
Win801D2650::Win801D2650(s16 X, s16 Y, s16 LAYER) : V8029C298(X, Y, 0x67, 0x9d, LAYER, ONE), BUTTON(EDITOR_SELECT) {
  CURSOR.X = -1;
  CURSOR.Y = -1;
}
