// the functions of src/game/menu that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// not in menu_functions.h because some file declares one another way or has other types, see tools/proto_apart.tsv
// the second part needs c++ mode, include this again after #pragma cplusplus on to get it
#ifndef INCLUDE_GAME_PROTO_MENU_FUNCTIONS_APART_H
#define INCLUDE_GAME_PROTO_MENU_FUNCTIONS_APART_H
#include "m2c/port.h"
#include "game/bases/bases_work.h"
#include "game/menu/list_window_record.h"
#include "game/menu/window_corners.h"
#include "game/menu/window_point.h"
#include "game/rect16.h"
#ifdef __cplusplus
extern "C" {
#endif
Win8029C270 *ListWindowDestroy(Win8029C270 *WINDOW, s16 FLAGS);
void Gfx2DCallSetClip(void *UNUSED, Rect16 *CLIP);
Pt8014071C *WindowClientCorner(const Rec8014071C *WINDOW);
Pt8014071C *WindowCorner(const Rec8014071C *WINDOW);
Pt8014071C *WindowPointAdd(Pt8014071C *POINT, Pt8014071C OTHER);
void WindowPointAssign(Pt8014071C *DEST, Pt8014071C SOURCE);
void WindowPointAssignInner(Pt8014071C *DEST, Pt8014071C SOURCE);
void WindowPointSum(Pt8014071C *SUM, Pt8014071C *LEFT, Pt8014071C *RIGHT);
void WindowsInput(BasesListProc *PROCESS);
void WindowsShow(BasesListProc *PROCESS);
void WindowsHide(BasesListProc *PROCESS);
void WindowRaise(BasesListProc *PROCESS, void *WINDOW);
BasesListProc *WindowListInit(BasesListProc *PROCESS);
#ifdef __cplusplus
}
#endif
#endif

#if defined(__cplusplus) && !defined(INCLUDE_GAME_PROTO_MENU_FUNCTIONS_APART_H_CPP)
#define INCLUDE_GAME_PROTO_MENU_FUNCTIONS_APART_H_CPP
#include "game/menu/ui_constructors.h"
#include "game/menu/window_point.h"
extern "C" {
Pt8014071C *ScreenToWindow(void *WINDOW, Pt8014071C *OUT, Pt8014071C *IN);
void WindowRemove(BasesListProc *OWNER, V80299D84 *WINDOW);
void WindowAdd(BasesListProc *OWNER, V80299D84 *WINDOW);
}
#endif
