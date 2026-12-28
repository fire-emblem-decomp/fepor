#include "m2c/m2c_prelude.h"

#include "game/sound/sound_entry.h"

// the first row of the settings, the name of the sound
sptr SoundTestNameLabel(void) {
    return (sptr)PORT_BPTR(char, lbl_80375DC4->NAME);
}
