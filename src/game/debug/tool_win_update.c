#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions_apart.h"
#include "game/system/pad_record.h"
#pragma cplusplus on
#include "game/proto/debug_functions_apart.h"
#include "game/debug/tool_window_lists.h"

extern "C" {

// gives a window of the battle preview the pad: what is held, what went down now and the same with the slow repeat
void ToolWinUpdate(MenuIface800D7E98 *WINDOW) {
  WINDOW->v1(PLAYER_PAD->held, PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held), PLAYER_PAD->trig);
}
}
