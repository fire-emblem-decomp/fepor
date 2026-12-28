#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/debug_functions.h"
#include "game/debug/effect_window.h"

void PreviewPlayEffect(s32 INDEX);

// "ok" plays the effect the cursor of the list is on, the window stays
s32 EffectWinOk(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
    PreviewPlayEffect(ListBoxGetSelected(lbl_80375E50->LIST));
    return 0;
}
