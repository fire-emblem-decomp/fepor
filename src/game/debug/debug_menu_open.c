#include "m2c/m2c_prelude.h"
#include "game/menu/menu_work.h"
#include "game/system/proc_record.h"
#include "game/proto/menu.h"
#ifdef __MWERKS__
#include "game/debug/debug_page_objects.h"
#else
#pragma cplusplus on
#include "game/debug/debug_menu_items.h"
#endif

// opens the debug menu "Murakami" from the one it is listed in
PORT_C_ENTRY s32 DebugMenuOpen(void *ITEM, Proc802B0BB8 *PARENT) {
    MenuOpen(&lbl_80375D74, PARENT, 0);
    return MENU_SOUND_SELECT;
}
