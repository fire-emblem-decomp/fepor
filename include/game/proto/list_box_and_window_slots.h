#ifndef INCLUDE_GAME_PROTO_LIST_BOX_AND_WINDOW_SLOTS_H
#define INCLUDE_GAME_PROTO_LIST_BOX_AND_WINDOW_SLOTS_H

#include "game/menu/menu_work.h"
#ifdef __cplusplus
class Menu8029C048;
#else
typedef struct Menu8029C048 Menu8029C048;
#endif
typedef struct ListBox800DDC34 ListBox800DDC34;
typedef struct MenuArg800E3238 MenuArg800E3238;
struct Widget800E30D0;
#ifdef __MWERKS__
typedef struct MenuObject80139C78 MenuObject80139C78;
#else
typedef struct V8029BA44 MenuObject80139C78;
#endif
struct Ctor80195C0C;
typedef struct MenuObject801CD258 MenuObject801CD258;
#ifdef __MWERKS__
typedef struct Mgr_801D2158 Mgr_801D2158;
typedef struct Obj_801D2158 Obj_801D2158;
#else
struct BasesListProc;
struct Win801D2650;
#endif
struct Pos__10;
typedef struct S_800E3238 S_800E3238;

typedef struct Actor800E68A4 Obj__5916;

PORT_C_BEGIN
void ListBoxRelease(void *OBJECT);
void ListBoxDrag(ListBox800DDC34 *LIST, s32 POINTER_X, s32 POINTER_Y);
void ListBoxPress(ListBox800DDC34 *LIST, s32 POINTER_X, s32 POINTER_Y);
void ListBoxPadInput(ListBox800DDC34 *LIST, s32 X, s32 Y, u32 KEYS);
void ListBoxUpdate(ListBox800DDC34 *LIST);
void RectDraw(struct Widget800E30D0 *OBJECT);
void PlacedWidgetSetPositionPoint(S_800E3238 *WIDGET, MenuArg800E3238 *POSITION);
s16 ColumnMenuRowCount(Menu8029C048 *MODEL, MenuProc *MENU);
MenuObject80139C78 *UnitSummaryDestroy(MenuObject80139C78 *WINDOW, s16 DELETES);
void BagShopCursorPosition(struct Pos__10 *OUT, const struct Ctor80195C0C *BAG);
void CameraEditorInput(MenuObject801CD258 *ARG0, u32 ARG1, u32 ARG2, u32 ARG3);
#ifdef __MWERKS__
void EditorButtonsDrawCursor(Obj_801D2158 *arg0, Mgr_801D2158 *arg1);
#else
void EditorButtonsDrawCursor(struct Win801D2650 *WINDOW, struct BasesListProc *OWNER);
#endif
void ActorWidgetPlaceHeld(Obj__5916 *ACTOR);
PORT_C_END
#endif
