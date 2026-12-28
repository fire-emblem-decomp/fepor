#ifndef GAME_EVENT_UNITS_SCRIPT_H
#define GAME_EVENT_UNITS_SCRIPT_H
#include "game/system/proc_record.h"

// the script E_MuEventInst. its process is the parent of everything an event sets going on the map and ends when all of that is over
PORT_C_BEGIN
extern ProcWord EventUnitsScript[9];
PORT_C_END

#endif
