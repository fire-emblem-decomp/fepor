#ifndef GAME_EXP_WINDOW_STRINGS_H
#define GAME_EXP_WINDOW_STRINGS_H

#ifdef __MWERKS__
#define POOL_STRING80285EE0(OFFSET, TARGET) (lbl_80285EE0 + (OFFSET))
#else
#include "game/menu/exp_window_pool.h"
#define POOL_STRING80285EE0(OFFSET, TARGET) (TARGET)

PORT_C_BEGIN
extern char lbl_80285EE0[0x11a];
PORT_C_END

#endif

#endif
