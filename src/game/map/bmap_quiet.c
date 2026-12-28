#include "m2c/m2c_prelude.h"
#include "game/proto/sound_manager.h"

#define FADE_MSEC 1000

// quiets the map before a battle scene
void BMapQuiet(void) {
  BGMPauseAll(FADE_MSEC);
  ENVStopAll(FADE_MSEC);
  if (BGMFind(SoundGetBattleMusic()) != -1) {
    BGMStop(SoundGetBattleMusic(), 0);
  }
  SoundMapMusicOff();
}
