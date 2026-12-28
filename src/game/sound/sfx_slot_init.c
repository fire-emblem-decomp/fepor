#include "m2c/m2c_prelude.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/proto/sound_functions.h"
#include "game/sound/sound_slots.h"

// the constructor of a channel for sound effects
void SFXSlotInit(void *CHANNEL) {
#ifdef __MWERKS__
    Slot80339F08Raw *SLOT = (Slot80339F08Raw *)CHANNEL;
    SLOT->VOICE = VTABLE_ADDRESS_8028EBE0(lbl_8029C85C);
    SLOT->VT = VTABLE_ADDRESS_8028EBE0(lbl_8029C7C4);
    SLOT->VOICE = VTABLE_ADDRESS_8028EBE0(lbl_8029C660);
#else
    port_sound_slot_reset(CHANNEL);
#endif
}
