// hand-written, the c view (the hidden-return and string layout as plain records) and under mwcc the c++ class view
// the second part needs c++ mode, include this again after #pragma cplusplus on to get it
#ifndef INCLUDE_GAME_PROTO_TOOL_WIN_CREATE_H
#define INCLUDE_GAME_PROTO_TOOL_WIN_CREATE_H
#include "m2c/port.h"
#include "game/strraw.h"
#include "game/debug/tool_window_menu.h"

#ifdef __MWERKS__
struct Layout800E8D50;
#ifndef __cplusplus
Menu800D7AA0 *ToolWinCreate(Menu800D7AA0 *MENU, struct Layout800E8D50 *LAYOUT, s32 X, s32 Y,
  const StrRaw *FILE, const StrRaw *NAME);
#endif
#else
#include "game/widget/layout_functions.h"

PORT_C_ENTRY Menu800D7AA0 *ToolWinCreate(Menu800D7AA0 *MENU, Layout800E8D50 *LAYOUT, s32 X, s32 Y,
  const StrRaw *FILE, const StrRaw *NAME);
#endif

#endif

#if defined(__cplusplus) && !defined(INCLUDE_GAME_PROTO_TOOL_WIN_CREATE_H_CPP)
#define INCLUDE_GAME_PROTO_TOOL_WIN_CREATE_H_CPP
#ifdef __MWERKS__
struct Str;
struct Layout800E8D50;
extern "C" Menu800D7AA0 *ToolWinCreate(Menu800D7AA0 *, Layout800E8D50 *, sptr, sptr,
  const Str &, const Str &);
#endif
#endif
