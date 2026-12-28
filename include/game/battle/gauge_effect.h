#ifndef GAME_GAUGE_EFFECT_H
#define GAME_GAUGE_EFFECT_H

#include "game/battle/gauge_effect_list.h"
#ifdef __MWERKS__
#include "game/widget/layout_items.h"
#endif

PORT_C_BEGIN
#ifndef __MWERKS__
struct Number8012421C;
#endif
void NumberShowEffects(struct Number8012421C *NUMBER, GaugeEffectList *LIST);
void NumberShake(struct Number8012421C *NUMBER, GaugeEffectList *LIST, f32 POWER, f32 SPEED, s32 TICKS);
PORT_C_END
#endif
