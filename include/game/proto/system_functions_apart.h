// the functions of src/game/system that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// not in system_functions.h because some file declares one another way or has other types, see tools/proto_apart.tsv
#ifndef INCLUDE_GAME_PROTO_SYSTEM_FUNCTIONS_APART_H
#define INCLUDE_GAME_PROTO_SYSTEM_FUNCTIONS_APART_H
#include "m2c/port.h"
#include "game/map/map_effect_work.h"
#include "game/system/aram_blocks.h"
#include "game/system/module_header.h"
#ifdef __cplusplus
extern "C" {
#endif
s32 GetRnd(s32 arg0);
u8 *ModuleGetSymbolName(Hdr80375060 *MODULE, s32 INDEX);
s32 ModuleCountSymbols(Hdr80375060 *MODULE);
void *ModuleLoad(const char *PATH);
Hdr80375060 *ModuleGetHeader(Hdr80375060 *MODULE);
void SettingsLoad(void *OPTIONS, void *STREAM);
void SettingsSave(void *OPTIONS, void *STREAM);
Aram8033C270 *AramAllocBlock(u32 SIZE);
Aram8033C270 *AramFreeBlock(Aram8033C270 *LIST, Aram8033C270 *BLOCK);
void AramTouchFile(Aram8033C270 *BLOCK);
void AramCopyDone(AramRequestAddress REQUEST);
void AramMoveDone(AramRequestAddress REQUEST);
void AramLoadFile(Aram8033C270 *BLOCK, void *DATA, AramCallback CALLBACK, void *CONTEXT);
#ifdef __cplusplus
}
#endif
#endif
