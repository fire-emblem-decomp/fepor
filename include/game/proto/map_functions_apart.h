// the functions of src/game/map that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// not in map_functions.h because some file declares one another way or has other types, see tools/proto_apart.tsv
// the second part needs c++ mode, include this again after #pragma cplusplus on to get it
#ifndef INCLUDE_GAME_PROTO_MAP_FUNCTIONS_APART_H
#define INCLUDE_GAME_PROTO_MAP_FUNCTIONS_APART_H
#include "m2c/port.h"
#include "game/map/map_objects_list.h"
#include "game/map/map_record.h"
#include "game/system/proc_record.h"
#ifdef __cplusplus
extern "C" {
#endif
struct Proc802B0BB8;
void CollectStoneTargets(s8 X, s8 Y);
void CollectHammerneTargets(void *UNIT);
#ifndef __MWERKS__
void CollectShooterTargets(void *UNIT, EvEntry80335B58 *SHOOTER);
#endif
void *MapGetCurrent(void);
void MapPictureFree(void);
void MapPictureOpenWhole(Obj8037554C *MAP, s32 WIDTH, s32 HEIGHT, Proc802B0BB8 *PARENT);
s32 MapListRoof(void *MAP, void *ROOF, void *LIST);
void *BMGetOrder(u8 *STATE, u8 ARMY);
s32 BMGetPlayTime(void *STATE, u32 *HOURS, u32 *MINUTES, u32 *SECONDS);
void CtrlInfoSlideOutLater(void *ARG0);
#ifdef __cplusplus
}
#endif
#endif

#if defined(__cplusplus) && !defined(INCLUDE_GAME_PROTO_MAP_FUNCTIONS_APART_H_CPP)
#define INCLUDE_GAME_PROTO_MAP_FUNCTIONS_APART_H_CPP
#include "game/map/target_list.h"
extern "C" {
s32 PlaceLinkDown(Pos802F99C0 *PLACE, s32 *UNUSED_ARGUMENT);
s32 PlaceLinkRight(Pos802F99C0 *PLACE, s32 *UNUSED_ARGUMENT);
s32 PlaceLinkUp(Pos802F99C0 *PLACE, s32 *UNUSED_ARGUMENT);
s32 PlaceLinkLeft(Pos802F99C0 *PLACE, s32 *UNUSED_ARGUMENT);
}
#endif
