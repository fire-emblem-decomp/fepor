// hand-edited from the generated header: the c view (a menu and a string record) and under mwcc the c++ class view
// the second part needs c++ mode, include this again after #pragma cplusplus on to get it
#ifndef INCLUDE_GAME_PROTO_TOOL_WIN_FIND_H
#define INCLUDE_GAME_PROTO_TOOL_WIN_FIND_H
#include "game/strraw.h"
#ifdef __cplusplus
extern "C" {
#endif
#if !defined(__MWERKS__) || !defined(__cplusplus)
// finds the child window of the menu named by the string, the string is copied
#ifdef __MWERKS__
struct Win800E4ED4 *ToolWinFind(struct Menu800D7AA0 *ARG0, const StrRaw *ARG1);
#else
struct Widget800DFFEC *ToolWinFind(struct Menu800D7AA0 *ARG0, const StrRaw *ARG1);
#endif
#endif
#ifdef __cplusplus
}
#endif
#endif

#if defined(__cplusplus) && !defined(INCLUDE_GAME_PROTO_TOOL_WIN_FIND_H_CPP)
#define INCLUDE_GAME_PROTO_TOOL_WIN_FIND_H_CPP
#ifdef __MWERKS__
struct Str;
extern "C" struct Win800E4ED4 *ToolWinFind(struct Menu800D7AA0 *, const Str &);
#endif
#endif
