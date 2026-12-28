#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/tag_window.h"

// cancel in the window for a motion tag
s32 TagWinCancel(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
    ToolWinHide((void *)(sptr)lbl_80375BC0);
    return 0;
}
