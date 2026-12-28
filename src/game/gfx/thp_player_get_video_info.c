#include "m2c/m2c_prelude.h"
#include "game/gfx/thp_player_record.h"
#include "game/proto/gfx_functions.h"
#ifdef PORT_GAME_SDK
void *memcpy(void *TARGET, const void *SOURCE, u32 SIZE);
#endif

s32 THPPlayerGetVideoInfo(void *INFO) {
  THPPlayer *PLAYER = &THPActivePlayer;

  if (PLAYER->open != 0) {
    memcpy(INFO, &PLAYER->videoInfo, sizeof(THPVideoInfo));
    return 1;
  }
  return 0;
}
