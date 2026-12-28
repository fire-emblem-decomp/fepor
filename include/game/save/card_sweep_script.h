#ifndef GAME_CARD_SWEEP_SCRIPT_H
#define GAME_CARD_SWEEP_SCRIPT_H
#include "game/system/proc_record.h"

// event script table (word stream of opcodes and pointers) at 0x802A41C4
PORT_C_BEGIN
extern ProcWord CARD_SWEEP_SCRIPT[23];
PORT_C_END
#endif
