// on/off flags 803759C8 to 803759CA, the same shape. 803759CA: flipped with ^= 1 by debug_menu.c, set to 1 by title.c, tested by game_main.c
#ifndef GAME_DEBUG_SHOW_FLAGS_H
#define GAME_DEBUG_SHOW_FLAGS_H
PORT_C_BEGIN
extern u8 DEBUG_SHOW_PROCESSES;
PORT_C_END
PORT_C_BEGIN
extern u8 DEBUG_SHOW_TIMES;
PORT_C_END
PORT_C_BEGIN
extern u8 DEBUG_SHOW_GPU;
PORT_C_END
#endif
