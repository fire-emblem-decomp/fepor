#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/list_box.h"
#include "game/debug/battle_window.h"

// the clear button: empties the list of actions
s32 BattleWinClear(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
    ListBoxClear((char *)(sptr)BATTLE_WIN->SEQ_LIST);
    return 0;
}
