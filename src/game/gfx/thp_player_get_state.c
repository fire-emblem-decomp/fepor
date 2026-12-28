#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions_apart.h"
#include "game/gfx/thp_player_record.h"

u8 THPPlayerGetState(void) {
  return THPActivePlayer.state;
}
