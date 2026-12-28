#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/debug_functions.h"
#include "game/debug/battle_window.h"

#ifdef __MWERKS__
void ListBoxRemove(void *arg0, sptr arg1);
#else
#include "game/widget/list_box_record.h"
#endif

// the remove button: takes out the selected action
s32 BattleWinRemove(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
    ListBoxRemove(PORT_CAST(ListBox800DDC34 *, BATTLE_WIN->SEQ_LIST), ListBoxGetSelected(BATTLE_WIN->SEQ_LIST));
    return 0;
}
