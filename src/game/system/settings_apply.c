#include "m2c/m2c_prelude.h"
#include "game/sound/sound_volumes.h"
#include "game/system/game_settings.h"
#include "game/proto/system_functions.h"
#include "game/proto/sound_manager.h"
#include "game/proto/video.h"
#ifdef PORT_GAME_SDK
u32 OSGetSoundMode(void);
#endif

// puts the settings to work: the volumes, the sound output and the picture. a console that is set to mono stays at mono
void SettingsApply(Glb8033A708Settings *SETTINGS) {
  BGM_VOLUME = SETTINGS->MUSIC_VOLUME;
  SFX_VOLUME = SETTINGS->EFFECT_VOLUME;
  if (OSGetSoundMode() == 1) {
    if (SETTINGS->OPT.F.SOUND_OUTPUT == 0) {
      SETTINGS->OPT.F.SOUND_OUTPUT = 1;
    }
    SoundSetOutput(SETTINGS->OPT.F.SOUND_OUTPUT);
  } else {
    SETTINGS->OPT.F.SOUND_OUTPUT = 0;
    SoundSetOutput(SETTINGS->OPT.F.SOUND_OUTPUT);
  }
  ScreenSetAdjustment((u8)SETTINGS->SCREEN_X, (u8)SETTINGS->SCREEN_Y, (u8)SETTINGS->SCREEN_BRIGHTNESS);
}
