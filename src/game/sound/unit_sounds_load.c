#include "m2c/m2c_prelude.h"
#include "game/proto/sound_functions.h"
#include "game/proto/sound.h"

// loads the sound bank of a unit
void UnitSoundsLoad(u8 BANK) {
    SndLoadGroup(BANK);
}
