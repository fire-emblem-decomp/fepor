#include "m2c/m2c_prelude.h"
#include "game/menu/menu_work.h"
#include "game/proto/map_item_menus.h"
#include "game/debug/debug_page_strings.h"

s32 DebugTwoItemDialogPick(void) {
    DialogOpen2Items(lbl_8027F678 + 0x16A, lbl_8027F678 + 0x173);
    return MENU_CLOSE | MENU_SOUND_SELECT;
}
