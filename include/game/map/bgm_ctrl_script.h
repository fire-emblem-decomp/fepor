// resource descriptor stream at 0x8028ED50 in .data, 11 words (the "E_BMapBGMCtrl" resource). a tag word is followed by a variable
// number of operand words (names, function addresses, numbers), so it stays a word array. its address is passed to the
// resource functions ProcFind, ProcStartBlocking and ProcStart
#ifndef GAME_BGM_CTRL_SCRIPT_H
#define GAME_BGM_CTRL_SCRIPT_H
#include "game/system/proc_record.h"

PORT_C_BEGIN
extern ProcWord BGM_CTRL_SCRIPT[11];
PORT_C_END

#endif
