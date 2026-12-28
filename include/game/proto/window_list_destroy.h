// a function with a header of its own, as other files declare it another way or have types it needs, see tools/proto_apart.tsv
// (kept by tools/proto_regroup.py)
// the second part needs c++ mode, include this again after #pragma cplusplus on to get it
#ifndef INCLUDE_GAME_PROTO_WINDOW_LIST_DESTROY_H
#define INCLUDE_GAME_PROTO_WINDOW_LIST_DESTROY_H
#include "m2c/port.h"
#ifdef __cplusplus
extern "C" {
#endif
#ifdef __cplusplus
}
#endif
#endif

#if defined(__cplusplus) && !defined(INCLUDE_GAME_PROTO_WINDOW_LIST_DESTROY_H_CPP)
#define INCLUDE_GAME_PROTO_WINDOW_LIST_DESTROY_H_CPP
#include "game/menu/elem_list.h"
extern "C" {
ElemListObj *WindowListDestroy(ElemListObj *PROCESS, s16 FLAGS);
}
#endif
