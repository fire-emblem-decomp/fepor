#include "m2c/m2c_prelude.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/proto/sound_functions.h"
#include "game/sound/sound_slots.h"
#ifdef __MWERKS__
extern u8 lbl_8029C848[];
#endif

// the constructor of a channel for music
void BGMSlotInit(void *CHANNEL) {
#ifdef __MWERKS__
    Slot80339F08Raw *SLOT = (Slot80339F08Raw *)CHANNEL;
    SLOT->VOICE = VTABLE_ADDRESS_8028EBE0(lbl_8029C85C);
    SLOT->VT = VTABLE_ADDRESS_8028EBE0(lbl_8029C7C4);
    SLOT->VOICE = VTABLE_ADDRESS_8028E1BC(lbl_8029C848);
#else
    port_sound_slot_reset(CHANNEL);
#endif
}
