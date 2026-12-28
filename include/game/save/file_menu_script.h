#ifndef GAME_FILE_MENU_SCRIPT_H
#define GAME_FILE_MENU_SCRIPT_H
#include "game/system/proc_record.h"

// resource descriptor stream at 0x802A3F3C in .data, 23 words. a tag word is followed by a
// variable number of operand words (strings, numbers, function addresses), so it stays a word array
PORT_C_BEGIN
extern ProcWord FILE_MENU_SCRIPT[23];
PORT_C_END

#endif
