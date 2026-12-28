#include "m2c/m2c_prelude.h"
#include "game/proto/thp_player_set_volume.h"
#include "game/gfx/thp_player_record.h"

#ifdef PORT_GAME_SDK
u32 AIGetDSPSampleRate(void);
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 level);
#endif

// the loudest, and the longest a change can take
#define VOLUME_MAX 127
#define TIME_MAX 60000

// goes to a volume within a time in milliseconds. THPMixAudio takes a step with each sample
s32 THPPlayerSetVolume(s32 vol, s32 time) {
  s32 old;
  s32 samplePerMs;

  if (THPActivePlayer.open && THPActivePlayer.audioExist) {
    if (AIGetDSPSampleRate() == 0) {
      samplePerMs = 32;
    } else {
      samplePerMs = 48;
    }
    if (vol > VOLUME_MAX) {
      vol = VOLUME_MAX;
    }
    if (vol < 0) {
      vol = 0;
    }
    if (time > TIME_MAX) {
      time = TIME_MAX;
    }
    if (time < 0) {
      time = 0;
    }
    old = OSDisableInterrupts();
    THPActivePlayer.targetVolume = vol;
    if (time) {
      THPActivePlayer.rampCount = samplePerMs * time;
      THPActivePlayer.deltaVolume = (THPActivePlayer.targetVolume - THPActivePlayer.curVolume) / THPActivePlayer.rampCount;
    } else {
      THPActivePlayer.curVolume = THPActivePlayer.targetVolume;
      THPActivePlayer.rampCount = 0;
    }
    OSRestoreInterrupts(old);
    return 1;
  }
  return 0;
}
