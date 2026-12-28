#include "m2c/m2c_prelude.h"
#include "game/gfx/thp_player_record.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/thp_draw.h"
#pragma use_lmw_stmw on

// draws the picture that is on now and gives its number in the movie, -1 without one
s32 THPPlayerDrawCurrentFrame(void *MODE, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT) {
  THPPlayer *PLAYER;

  PLAYER = &THPActivePlayer;
  if (PLAYER->open != 0 && PLAYER->state && PLAYER->dispTextureSet != NULL) {
    THPGXYuv2RgbSetup(MODE);
    THPGXYuv2RgbDraw((void *)PLAYER->dispTextureSet->ytexture, (void *)PLAYER->dispTextureSet->utexture, (void *)PLAYER->dispTextureSet->vtexture, X, Y, THPActivePlayer.videoInfo.xSize, THPActivePlayer.videoInfo.ySize, WIDTH, HEIGHT);
    THPGXRestore();
    return (PLAYER->dispTextureSet->frameNumber + THPActivePlayer.initReadFrame) % THPActivePlayer.header.numFrames;
  }
  return -1;
}
