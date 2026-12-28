#ifndef GAME_CARD_SAVE_SCRIPT_H
#define GAME_CARD_SAVE_SCRIPT_H

#include "game/system/proc_record.h"

// the process script that memory_card.c defines and card_jobs.c starts
PORT_C_BEGIN
extern ProcWord CARD_SAVE_SCRIPT[];
PORT_C_END

#endif
