#include "m2c/m2c_prelude.h"
#include "game/map/auxiliary_last_entry.h"

// the cursor of the menu starts on the entry it was on. ENTRY_PICK_UNITS of auxiliary.c
u8 AuxiliaryUnitsState(void) {
  return AUXILIARY_LAST_ENTRY == 0x80;
}
