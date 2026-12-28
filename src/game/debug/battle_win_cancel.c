#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/battle_window.h"

// the cancel button of the battle editor
s32 BattleWinCancel(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
    ToolWinHide((void *)(sptr)BATTLE_WIN);
    return 0;
}
