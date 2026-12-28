#ifndef GAME_LAYER_FUNCTIONS_H
#define GAME_LAYER_FUNCTIONS_H

#include "game/widget/layer_record.h"

PORT_C_BEGIN
Layer800DC908 *LayerCreateFromConfig(Layer800DC908 *LAYER, struct ResIface *RES, void *CONFIG, s32 INDEX);
Layer800DC908 *LayerCreate(Layer800DC908 *LAYER, struct ResIface *RES, const StrRaw *NAME, s32 INDEX);
Widget800DFFEC *WidgetCreate(Widget800DFFEC *WIDGET, struct ResIface *RES, const StrRaw *CLASS, const StrRaw *NAME, const StrRaw *LAYER);
void LayoutFadeLayer(struct ResIface *RES, const StrRaw *NAME, s32 TICKS, f32 STEP);
Layer800DC908 *LayoutFindLayer(struct ResIface *RES, const StrRaw *NAME);
PORT_C_END

#endif
