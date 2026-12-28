// resource descriptor stream at 0x8029AA38 in .data, 6 words. a tag word is followed by a variable
// number of operand words (names, function addresses, numbers), so it stays a word array. its address is passed to the
// resource functions ProcFind, ProcStartBlocking and ProcStart
#ifndef GAME_BUILD_EVENT_SKIP_SCRIPT_H
#define GAME_BUILD_EVENT_SKIP_SCRIPT_H
#include "game/system/proc_record.h"

PORT_C_BEGIN
extern ProcWord BUILD_EVENT_SKIP_SCRIPT[6];
PORT_C_END

#endif
