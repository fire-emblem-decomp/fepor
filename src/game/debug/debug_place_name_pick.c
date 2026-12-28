#include "m2c/m2c_prelude.h"
#include "game/menu/menu_work.h"
#include "game/proto/place_name.h"

#include "game/debug/debug_page_strings.h"

// shows the name of a place, as an event does. this one is "crimea"
s32 DebugPlaceNamePick(void) {
  PlaceNameShow(0x17C, 0x50, 1, (sptr)(lbl_8027F678 + 0x138), 0xFA, 0x7D0, 0xFA, (Proc802B0BB8 *)3);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
