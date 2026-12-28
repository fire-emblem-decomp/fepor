#ifndef GAME_PROC_STRINGS_H
#define GAME_PROC_STRINGS_H

#ifdef __MWERKS__
#define POOL_STRING80270A28(OFFSET, TARGET) (lbl_80270A28 + (OFFSET))
#else
#define POOL_STRING80270A28(OFFSET, TARGET) (TARGET)
#include "game/system/proc_pool.h"

PORT_C_BEGIN
extern char lbl_80270A28[0xd];
PORT_C_END

#endif

#endif
