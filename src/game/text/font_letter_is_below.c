#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"

// the order of the letters in a font, for the binary searches
u8 FontLetterIsBelow(FontGlyph *LETTER, u16 CODE) { return LETTER->CODE < CODE; }
