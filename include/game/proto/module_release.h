// a function with a header of its own, as other files declare it another way or have types it needs, see tools/proto_apart.tsv
// (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_MODULE_RELEASE_H
#define INCLUDE_GAME_PROTO_MODULE_RELEASE_H
#include "m2c/port.h"
#include "game/system/module_header.h"
#ifdef __cplusplus
extern "C" {
#endif
void ModuleRelease(Hdr80375060 *MODULE);
#ifdef __cplusplus
}
#endif
#endif
