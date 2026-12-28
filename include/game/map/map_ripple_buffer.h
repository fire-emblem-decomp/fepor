#ifndef GAME_MAP_RIPPLE_BUFFER_H
#define GAME_MAP_RIPPLE_BUFFER_H

// front texel buffer pointer at 0x80375B88 (the 8-byte object is read as a pointer pair, only [0] is used)
PORT_C_BEGIN
extern void *MapRippleNext[2];
PORT_C_END
#endif
