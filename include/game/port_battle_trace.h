#ifndef GAME_PORT_BATTLE_TRACE_H
#define GAME_PORT_BATTLE_TRACE_H

#ifdef __cplusplus
extern "C" {
#endif

// one line a presented game frame about the battle scene and the screen fade, nothing without FEPOR_BATTLE_TRACE=1
void fepor_battle_trace_frame(unsigned int FRAME);

#ifdef __cplusplus
}
#endif

#endif
