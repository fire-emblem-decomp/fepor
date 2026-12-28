#include "m2c/m2c_prelude.h"
#include "game/proto/sound_functions.h"
#include "game/proto/sound.h"
#pragma cplusplus on
#include "game/sound/sound_manager_strings.h"
#include "game/sound/sound_slots.h"
extern "C" {

static inline void stop_channel(s8 INDEX) {
  if (INDEX >= 0) {
    Slot80339F08 *CHANNEL = &SFX_SLOTS[INDEX];
    if (CHANNEL->FLAGS & SLOT_USED) {
      CHANNEL->stop();
    }
  }
}

// drops the sound banks of the units on the map. the sounds out of them, whose names begin with "SFX_ARAM_", stop first
void UnitSoundsUnload(void) {
  const char *PREFIX = STR_SFX_ARAM;
  s32 i;
  for (i = 0; i < EFFECT_SLOTS; i++) {
    if (SFX_SLOTS[i].FLAGS & SLOT_USED) {
      const char *NAME = PORT_BPTR(char, SFX_SLOTS[i].SOUND->NAME);
      const char *LETTER = PREFIX;
      while (*NAME) {
        if (!*LETTER) {
          stop_channel(i);
          break;
        }
        if (*LETTER++ != *NAME++) {
          break;
        }
      }
    }
  }
  SndFreeGroups();
}
}
