#include "m2c/m2c_prelude.h"

#include "game/sound/sound_entry.h"

// the volume in the settings of the sound test
u8 SoundTestGetVolume(void) {
    return lbl_80375DC4->VOLUME;
}
