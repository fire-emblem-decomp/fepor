#include "m2c/m2c_prelude.h"
#include "game/system/game_settings.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/stream_write.h"

// writes the settings into a save
void SettingsSave(void *OPTIONS, void *STREAM) {
  const Glb8033A708Settings *SETTINGS = (const Glb8033A708Settings *)OPTIONS;
  StreamPutBytes(STREAM, sizeof(SETTINGS->OPT), OPTIONS);
  StreamPutU8(STREAM, SETTINGS->GRID_ALPHA);
  StreamPutU8(STREAM, (u8)SETTINGS->SCREEN_BRIGHTNESS);
  StreamPutU8(STREAM, (u8)SETTINGS->SCREEN_X);
  StreamPutU8(STREAM, (u8)SETTINGS->SCREEN_Y);
  StreamPutU8(STREAM, SETTINGS->MUSIC_VOLUME);
  StreamPutU8(STREAM, SETTINGS->EFFECT_VOLUME);
  StreamPutU8(STREAM, SETTINGS->DIFFICULTY);
  StreamPutU8(STREAM, SETTINGS->PADA7);
}
