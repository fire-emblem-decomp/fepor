// resource descriptor stream at 0x8028E9E8 in .data, 108 words (the "E_BMapPlph" resource). a tag word is followed by a variable
// number of operand words (names, function addresses, numbers), so it stays a word array. its address is passed to the
// resource functions ProcFind, ProcStartBlocking and ProcStart
#ifndef GAME_PLAYER_PHASE_SCRIPT_H
#define GAME_PLAYER_PHASE_SCRIPT_H
#include "game/system/proc_record.h"

PORT_C_BEGIN
extern ProcWord lbl_8028E9E8[108];
PORT_C_END

#endif
