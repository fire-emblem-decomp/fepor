#ifndef GAME_EVENT_EFFECT_WORK_H
#define GAME_EVENT_EFFECT_WORK_H

#include "game/system/proc_view.h"

typedef struct EventEffectWork {
  char NAME[0x20];
  s32 X;
  s32 Y;
} EventEffectWork;

PROC_VIEW(EventEffectProc, EventEffectWork)
PORT_LAYOUT(EventEffectWorkLayout,
  PORT_OFFSET(EventEffectProc, W.NAME) == 0x30 &&
  PORT_OFFSET(EventEffectProc, W.X) == 0x50 &&
  PORT_OFFSET(EventEffectProc, W.Y) == 0x54)

#endif
