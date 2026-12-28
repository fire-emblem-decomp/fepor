#include "m2c/m2c_prelude.h"
#include "game/sound/sound_volumes.h"
#include "game/system/game_settings.h"
#include "game/proto/save_functions.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/sound_manager.h"
#include "game/proto/video.h"
#ifdef PORT_GAME_SDK
u32 OSGetSoundMode(void);
#endif

// reads the settings from a save and puts them to work as SettingsApply does. a brightness of 0 is from a save without one
void SettingsLoad(void *OPTIONS, void *STREAM) {
  Glb8033A708Settings *SETTINGS;

  StreamGetBytes(STREAM, 4, OPTIONS);
  SETTINGS = (Glb8033A708Settings *)OPTIONS;
  SETTINGS->GRID_ALPHA = StreamGetU8(STREAM);
  SETTINGS->SCREEN_BRIGHTNESS = StreamGetU8(STREAM);
  if (SETTINGS->SCREEN_BRIGHTNESS == 0) {
    SETTINGS->SCREEN_BRIGHTNESS = 0x40;
  }
  SETTINGS->SCREEN_X = StreamGetU8(STREAM);
  SETTINGS->SCREEN_Y = StreamGetU8(STREAM);
  SETTINGS->MUSIC_VOLUME = StreamGetU8(STREAM);
  SETTINGS->EFFECT_VOLUME = StreamGetU8(STREAM);
  SETTINGS->DIFFICULTY = StreamGetU8(STREAM);
  SETTINGS->PADA7 = StreamGetU8(STREAM);
  BGM_VOLUME = SETTINGS->MUSIC_VOLUME;
  SFX_VOLUME = SETTINGS->EFFECT_VOLUME;
  if (OSGetSoundMode() == 1U) {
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
