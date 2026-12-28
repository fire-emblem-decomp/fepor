// the functions of src/game/debug that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// not in debug_functions.h because some file declares one another way or has other types, see tools/proto_apart.tsv
// the second part needs c++ mode, include this again after #pragma cplusplus on to get it
#ifndef INCLUDE_GAME_PROTO_DEBUG_FUNCTIONS_APART_H
#define INCLUDE_GAME_PROTO_DEBUG_FUNCTIONS_APART_H
#include "m2c/port.h"
#include "game/debug/anime_window.h"
#include "game/debug/tool_window_lists.h"
#include "game/strraw.h"
#ifdef __cplusplus
extern "C" {
#endif
#ifndef __MWERKS__
#include "game/widget/layout_functions.h"
#endif
struct Layout800E8D50;
void *PreviewWinCreate(MenuObj800D7E98 *o, struct Layout800E8D50 *a, s32 b, s32 c);
void *AnimeWinCreate(G80375B50 *o, struct Layout800E8D50 *a, s32 b, s32 c);
void WeaponWinAddName(MenuList800D7E98 *SCREEN, const StrBytes *NAME);
void *WeaponWinCreate(MenuList800D7E98 *STORAGE, struct Layout800E8D50 *LAYOUT, s32 X, s32 Y);
MenuList800D7E98 *TextureWinCreate(MenuList800D7E98 *STORAGE, struct Layout800E8D50 *LAYOUT, s32 X, s32 Y);
void EffectWinAdd(MenuList800D7E98 *SCREEN, const StrBytes *NAME);
MenuList800D7E98 *EffectWinCreate(MenuList800D7E98 *STORAGE, void *LAYOUT, s32 X, s32 Y);
#ifdef __cplusplus
}
#endif
#endif

#if defined(__cplusplus) && !defined(INCLUDE_GAME_PROTO_DEBUG_FUNCTIONS_APART_H_CPP)
#define INCLUDE_GAME_PROTO_DEBUG_FUNCTIONS_APART_H_CPP
#include "game/debug/tool_window_lists.h"
extern "C" {
void ToolWinUpdate(MenuIface800D7E98 *arg0);
}
#endif
