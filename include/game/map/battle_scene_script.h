// resource descriptor stream at 0x8028E588 in .data, 88 words (the "E_KiriEnt" resource). a tag word is followed by a variable
// number of operand words (names, function addresses, numbers), so it stays a word array. its address is passed to the
// resource functions ProcFind, ProcStartBlocking and ProcStart
#ifndef GAME_BATTLE_SCENE_SCRIPT_H
#define GAME_BATTLE_SCENE_SCRIPT_H
#include "game/system/proc_record.h"

PORT_C_BEGIN
extern ProcWord lbl_8028E588[88];
PORT_C_END

#endif
