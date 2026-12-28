// resource descriptor stream at 0x8029A5E4 in .data, 4 words. a tag word is followed by a variable
// number of operand words (names, function addresses, numbers), so it stays a word array. its address is passed to the
// resource functions ProcFind, ProcStartBlocking and ProcStart
#ifndef GAME_LESSON_TAKE_PAD_SCRIPT_H
#define GAME_LESSON_TAKE_PAD_SCRIPT_H
#include "game/system/proc_record.h"

PORT_C_BEGIN
extern ProcWord LESSON_TAKE_PAD_SCRIPT[4];
PORT_C_END

#endif
