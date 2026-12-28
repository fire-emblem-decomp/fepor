// the functions of src/game/gfx that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// not in gfx_functions.h because some file declares one another way or has other types, see tools/proto_apart.tsv
#ifndef INCLUDE_GAME_PROTO_GFX_FUNCTIONS_APART_H
#define INCLUDE_GAME_PROTO_GFX_FUNCTIONS_APART_H
#include "m2c/port.h"
#ifdef __cplusplus
extern "C" {
#endif
u8 THPPlayerGetState(void);
#ifdef __cplusplus
}
#endif
#endif
