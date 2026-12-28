#include "m2c/m2c_prelude.h"
#include "game/proto/sound_functions.h"
#include "game/proto/sound.h"

// how many of those banks are loaded
s32 UnitSoundsCountBanks(void) {
    return SndCountGroups();
}
