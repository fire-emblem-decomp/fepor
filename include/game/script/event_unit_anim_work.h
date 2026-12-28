#ifndef GAME_EVENT_UNIT_ANIM_WORK_H
#define GAME_EVENT_UNIT_ANIM_WORK_H

#include "game/system/proc_view.h"

#include "game/unit/unit_record.h"

// an animation that an event wants of a unit. ACTION is a UnitAnimationId, -1 once it plays, AMOUNT the ticks it is blended in
typedef struct EventUnitStateWork {
  u8 PAD30[0x24];
  Unit802BB9C4 *UNIT;
  u8 PAD58[0x8];
  s32 ACTION;
  s32 AMOUNT;
} EventUnitStateWork;

PROC_VIEW(EventUnitStateProc, EventUnitStateWork)
PORT_LAYOUT(EventUnitStateWorkLayout,
  PORT_OFFSET(EventUnitStateProc, W.UNIT) == 0x54 &&
  PORT_OFFSET(EventUnitStateProc, W.ACTION) == 0x60 &&
  PORT_OFFSET(EventUnitStateProc, W.AMOUNT) == 0x64)

#endif
