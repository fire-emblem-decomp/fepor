#ifndef GAME_TALK_STRINGS_H
#define GAME_TALK_STRINGS_H

#ifdef __MWERKS__
PORT_C_BEGIN
extern char lbl_8027DF90[];
PORT_C_END
#define POOL_STRING8027DF90(OFFSET, TARGET) (lbl_8027DF90 + (OFFSET))
#else
#include "game/event/talk_pool.h"
#define POOL_STRING8027DF90(OFFSET, TARGET) (TARGET)

PORT_C_BEGIN
extern char lbl_8027DF90[0x1d];
PORT_C_END

#endif

#endif
