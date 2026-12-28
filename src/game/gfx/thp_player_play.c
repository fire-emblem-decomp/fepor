#include "m2c/m2c_prelude.h"
#include "game/gfx/thp_player_record.h"
#include "game/proto/gfx_functions.h"

s32 THPPlayerPlay(void) {
  if (THPActivePlayer.open != 0 && (THPActivePlayer.state == THP_STATE_PREPARED || THPActivePlayer.state == THP_STATE_PAUSED)) {
    THPActivePlayer.state = THP_STATE_PLAYING;
    THPActivePlayer.prevCount = 0;
    THPActivePlayer.curCount = 0;
    THPActivePlayer.retaceCount = -1;
    return 1;
  }
  return 0;
}
