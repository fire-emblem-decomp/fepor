// resource descriptor stream at 0x8029ABF4 in .data, 13 words. a tag word is followed by a variable
// number of operand words (names, function addresses, numbers), so it stays a word array. its address is passed to the
// resource functions ProcFind, ProcStartBlocking and ProcStart
#ifndef GAME_BUILD_TBOX_SCRIPT_H
#define GAME_BUILD_TBOX_SCRIPT_H
#include "game/system/proc_record.h"

PORT_C_BEGIN
extern ProcWord BUILD_TBOX_SCRIPT[13];
PORT_C_END

#endif
