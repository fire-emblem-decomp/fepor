#ifndef GAME_CONVOY_STRINGS_H
#define GAME_CONVOY_STRINGS_H

PORT_C_BEGIN
extern char lbl_802792D0[];
PORT_C_END

// a text with the width of its letters in front
#define STR_NARROW_TEXT (lbl_802792D0 + 0x8) // "#X%02X%s#x"
// the debug list of the convoy
#define STR_CONVOY_LINE (lbl_802792D0 + 0x13) // "%3d:%-16s%2d/%2d\n"
#define STR_CONVOY_COUNT (lbl_802792D0 + 0x25)

#endif
