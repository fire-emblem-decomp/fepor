#include "m2c/m2c_prelude.h"
#include "game/proto/sound_functions.h"
#include "game/sound/sound_manager_strings.h"
#include "game/sound/sound_slots.h"

// whether a sound out of those banks plays
s32 UnitSoundsPlay(void) {
  const char *PREFIX = STR_SFX_ARAM;
  s32 i;
  for (i = 0; i < EFFECT_SLOTS; i++) {
    if (SFX_SLOTS[i].FLAGS & SLOT_USED) {
      const char *NAME = PORT_BPTR(char, SFX_SLOTS[i].SOUND->NAME);
      const char *LETTER = PREFIX;
      while (*NAME) {
        if (!*LETTER) {
          return 1;
        }
        if (*LETTER++ != *NAME++) {
          break;
        }
      }
    }
  }
  return 0;
}
