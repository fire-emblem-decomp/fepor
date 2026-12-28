#include "m2c/m2c_prelude.h"
#include "game/text/disc_message_font.h"

#ifndef __MWERKS__
Font MESSAGE_ROM_FONT;
#endif

// the constructor of the font
void RomFontClear(void) {
  MESSAGE_ROM_FONT.LETTERS = NULL;
  MESSAGE_ROM_FONT.COUNT = 0;
}

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const RomFontClear__ctor = (void *)RomFontClear;
