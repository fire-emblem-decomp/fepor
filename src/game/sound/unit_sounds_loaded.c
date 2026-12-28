#include "m2c/m2c_prelude.h"
#include "game/proto/sound_functions.h"
#include "game/proto/sound.h"

// whether the sound bank of a unit is loaded
s32 UnitSoundsLoaded(u8 BANK) {
    return SndGroupIsWanted(BANK);
}
