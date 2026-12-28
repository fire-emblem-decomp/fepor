#include "m2c/m2c_prelude.h"
#include "game/proto/sound.h"

// 1 when the sound banks that every screen needs are loaded. scripts wait for it
s32 CommonSoundsLoaded(void) {
    return SndCommonGroupsLoaded();
}
