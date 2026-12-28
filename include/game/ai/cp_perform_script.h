#ifndef GAME_CP_PERFORM_SCRIPT_H
#define GAME_CP_PERFORM_SCRIPT_H
#include "game/system/proc_record.h"

// 33-word .data table at 0x80298838 (address-based name), defined in cp_perform_act.c and passed to ProcStartBlocking.
// its words are a mix of small constants and code or string addresses
PORT_C_BEGIN
extern ProcWord lbl_80298838[33];
PORT_C_END

#endif
