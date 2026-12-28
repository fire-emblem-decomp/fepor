#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions.h"

#include "game/proto/window_brightness.h"
extern f32 lbl_80378AC0;

// the brightness of a window for Gfx2DStateBrightness, 0x80 is normal
s32 WindowDrawBrightness(void *WINDOW) {
    return (s32) (lbl_80378AC0 * WindowBrightness((Node_801397E8 *)WINDOW));
}
