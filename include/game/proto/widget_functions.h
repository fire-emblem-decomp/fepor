// the functions of src/game/widget that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// the second part needs c++ mode, include this again after #pragma cplusplus on to get it
#ifndef INCLUDE_GAME_PROTO_WIDGET_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_WIDGET_FUNCTIONS_H
#include "m2c/port.h"
#include "game/strraw.h"
#include "game/widget/widget_record.h"
#ifdef __cplusplus
extern "C" {
#endif
#ifndef __MWERKS__
#include "game/widget/layout_functions.h"
#endif
u8 SettingsReadLine(void *READER, const StrRaw *LINE, char *NAME, char (*VALUES)[0x20], s32 *VALUE_COUNT);
s32 ListBoxGetNames(s32 arg0);
void WidgetHide(void *arg0);
void WidgetShow(void *arg0);
void WidgetSetName(Widget800DFFEC *W, const StrRaw *NAME);
s32 WidgetGetLayerIndex(void *arg0);
void WidgetListAdd(void *OBJECT, void *CHILD);
void *WidgetListConstruct(void **SELF);
void **WidgetSortUpperBound(void **FIRST, void **LAST, void **VALUE);
void WidgetSortRotate(s32 *FIRST, s32 *MIDDLE, s32 *LAST, s32 TAG);
#ifdef __MWERKS__
void PictureSetCell(void *PICTURE, s32 TILE);
#else
struct Picture800E2BBC;
void PictureSetCell(struct Picture800E2BBC *PICTURE, s32 TILE);
#endif
s32 TextureGetSourceY(void *TEXTURE);
s32 TextureGetSourceX(void *TEXTURE);
s32 TextureGetCellHeight(void *OBJECT);
s32 TextureGetCellWidth(void *OBJECT);
s32 TextureLoadImage(void *OBJECT, void *PATH);
void ChildWindowLoseFocus(void *OBJECT);
void ChildWindowTakeFocus(void *OBJECT);
u8 ShadowGetDarkness(void);
void *SliderConstruct(void *STORAGE, void *SOURCE, void *CONFIG);
void *DropBoxGetValue(u8 *BOX, sptr INDEX);
void DropBoxSelect(void *BOX, s32 ROW);
s32 DropBoxGetSelected(void *BOX);
sptr DropBoxGetNames(sptr BOX);
#ifdef __cplusplus
}
#endif
#endif

#if defined(__cplusplus) && !defined(INCLUDE_GAME_PROTO_WIDGET_FUNCTIONS_H_CPP)
#define INCLUDE_GAME_PROTO_WIDGET_FUNCTIONS_H_CPP
#include "game/widget/placed_widget.h"
#include "game/widget/rect_widget.h"
#include "game/widget/texture_widget.h"
#include "game/widget/widget_list.h"
extern "C" {
void *WidgetListDestroy(List800E0A14 *LIST, s16 FLAGS);
Widget800E30D0 *RectWidgetConstruct(Widget800E30D0 *WIDGET, void *SOURCE, void *CONFIG);
void *PlacedWidgetConstruct(Widget800E3540 *WIDGET, void *SOURCE, void *CONFIG);
Widget800E4084 *TextureConstruct(Widget800E4084 *TEXTURE, void *LAYOUT, void *CONFIG);
}
#endif
