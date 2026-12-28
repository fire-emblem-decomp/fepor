#ifndef GAME_GAUGE_EFFECT_LIST_H
#define GAME_GAUGE_EFFECT_LIST_H

#include "game/strraw.h"

// the list of effect names a gauge draws, the third argument of GaugeDamage and the second of NumberShowEffects
typedef struct GaugeEffectList {
  s32 CAPACITY;
  s32 COUNT;
  StrRaw *ITEMS;
} GaugeEffectList;

#endif
