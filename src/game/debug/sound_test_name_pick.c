#include "m2c/m2c_prelude.h"
#include "game/proto/ident_base.h"
#include "game/proto/sound_manager.h"

#include "game/sound/sound_entry.h"

// a on the name plays the sound. music that plays already goes on
s32 SoundTestNamePick(void) {
    sptr NAME = (sptr)PORT_BPTR(char, lbl_80375DC4->NAME);
    if (!(((SndOpt80375DC4 *)IdentFind2((const char *)NAME))->FLAGS & SOUND_IS_MUSIC) || (SFXFind((char *)NAME) < 0)) {
        SFXPlay((char *)NAME, 0x64);
    }
    return 0;
}
