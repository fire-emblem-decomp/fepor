#ifndef GAME_EVENT_STATE_WORK_H
#define GAME_EVENT_STATE_WORK_H

#include "game/system/proc_view.h"

// the FADE of the next walks
#define EVENT_WALK_APPEARS 1
#define EVENT_WALK_VANISHES 2

// what an event script has set for the units it moves and for the map, E_EventState. it is gone with the event
typedef struct EventStateWork {
  // the cursor goes along with units that walk and with new ones (UnitFocusOn)
  u8 FOCUS;
  // nobody steps aside for a unit that walks (UnitSetHold)
  u8 HOLD;
  u8 FADE;
  // the player's setting, put back at the end
  u8 GRID_ALPHA;
  // more flags for the walks, WALK_SLOW and the step a unit faces like at the end
  u16 WALK_FLAGS;
  // 0 lets units walk off the map (SetOutLink)
  u8 EDGE_CLOSED;
  u8 SEPIA;
  // the battles are shown as the event wants it (SetEventBattle)
  u8 EVENT_BATTLE;
  u8 PAD39[0x3];
  // how many units of the script one tile has, for heights and places of the camera (SetEventCameraPrec)
  s32 PRECISION;
} EventStateWork;

PROC_VIEW(EventStateProc, EventStateWork)
PORT_LAYOUT(EventStateWorkLayout,
  PORT_OFFSET(EventStateProc, W.FOCUS) == 0x30 &&
  PORT_OFFSET(EventStateProc, W.HOLD) == 0x31 &&
  PORT_OFFSET(EventStateProc, W.FADE) == 0x32 &&
  PORT_OFFSET(EventStateProc, W.GRID_ALPHA) == 0x33 &&
  PORT_OFFSET(EventStateProc, W.WALK_FLAGS) == 0x34 &&
  PORT_OFFSET(EventStateProc, W.EDGE_CLOSED) == 0x36 &&
  PORT_OFFSET(EventStateProc, W.SEPIA) == 0x37 &&
  PORT_OFFSET(EventStateProc, W.EVENT_BATTLE) == 0x38 &&
  PORT_OFFSET(EventStateProc, W.PRECISION) == 0x3c)

#endif
