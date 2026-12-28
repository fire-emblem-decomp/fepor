#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#ifndef __MWERKS__
#pragma cplusplus on
#endif
#include "game/widget/layout_items.h"
#include "game/debug/anime_control_window.h"

// for the previous button of the motion preview while it is held: one frame back each tick, after the 8 ticks
// AnimeControlPrevious sets. the window never calls it
s32 AnimeControlPreviousHeld(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
    s32 TICKS;
    Slider800EE8FC *SLIDER;

    SLIDER = ANIME_CONTROL->SLIDER;
    TICKS = ANIME_CONTROL->HOLD_TICKS - 1;
    ANIME_CONTROL->HOLD_TICKS = TICKS;
    if (TICKS > 0) {
        return 0;
    }
    SLIDER->VALUE = (s32) (SLIDER->VALUE - 1);
    if ((s32) SLIDER->VALUE < 0) {
        SLIDER->VALUE = 0;
    }
    return 0;
}
