#ifndef GAME_AI_ACTIONS_H
#define GAME_AI_ACTIONS_H

#include "game/unit/unit_record.h"

#ifdef __MWERKS__
typedef void (*AiAction802986A8)(Unit802BB9C4 *);
#else
typedef s32 (*AiAction802986A8)(void);
#endif

PORT_C_BEGIN
extern AiAction802986A8 lbl_802986A8[4][6];
PORT_C_END

#endif
