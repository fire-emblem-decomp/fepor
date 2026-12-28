#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/effect_window.h"

// "cancel" in the list of effects of the battle editor: closes the window
s32 EffectWinCancel(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
    ToolWinHide((void *)(sptr)lbl_80375E50);
    return 0;
}
