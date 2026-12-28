#ifndef GAME_GAME_COMMAND_HANDLERS_H
#define GAME_GAME_COMMAND_HANDLERS_H

#include "game/system/proc_record.h"

typedef u8 (*ProcHandler8028DFB0)(Proc802B0BB8 *);

PORT_C_BEGIN
extern ProcHandler8028DFB0 lbl_8028DFB0[14];
PORT_C_END

#endif
