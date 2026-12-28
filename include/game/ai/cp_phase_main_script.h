// resource descriptor stream at 0x802987A8 in .data, 16 words. a tag word is followed by a variable
// number of operand words (names, function addresses, numbers), so it stays a word array. its address is passed to the
// resource functions ProcEndScript and ProcStartBlocking
#ifndef GAME_CP_PHASE_MAIN_SCRIPT_H
#define GAME_CP_PHASE_MAIN_SCRIPT_H
#include "game/system/proc_record.h"

PORT_C_BEGIN
extern ProcWord lbl_802987A8[16];
PORT_C_END

#endif
