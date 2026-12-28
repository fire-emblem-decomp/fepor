#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/anime_control_window.h"

// the cancel button of the motion preview
s32 AnimeControlCancel(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
    ToolWinHide((void *)(sptr)ANIME_CONTROL);
    return 0;
}
