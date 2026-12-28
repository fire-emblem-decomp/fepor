#include "m2c/m2c_prelude.h"

#include "game/sound/sound_entry.h"

void SoundTestSetVolume(struct Item8029CECC *SETTING, u8 VALUE) {
  lbl_80375DC4->VOLUME = VALUE;
}
