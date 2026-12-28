// resource descriptor stream at 0x8028ED98 in .data, 108 words (the "E_BMapMain" resource). a tag word is followed by a variable
// number of operand words (names, function addresses, numbers), so it stays a word array. its address is passed to the
// resource functions ProcFind, ProcStartBlocking and ProcStart
#ifndef GAME_BMAP_MAIN_SCRIPT_H
#define GAME_BMAP_MAIN_SCRIPT_H
#include "game/system/proc_record.h"

PORT_C_BEGIN
extern ProcWord BMAP_MAIN_SCRIPT[108];
PORT_C_END

#endif
