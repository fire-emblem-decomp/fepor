#ifndef GAME_PLACE_NAME_WORK_H
#define GAME_PLACE_NAME_WORK_H

#include "game/system/proc_view.h"

// where a message is. HOLD -1 waits for PlaceNameHideAll or PlaceNameHide
typedef enum TimedMessageState {
  MESSAGE_FADES_IN = 0,
  MESSAGE_HOLDS = 5,
  MESSAGE_FADES_OUT = 10
} TimedMessageState;

// STYLE, what X is
#define MESSAGE_FROM_LEFT 1
#define MESSAGE_FROM_RIGHT 2

// the name of a place over a scene (E_Timei), all times in ticks
typedef struct TimedMessageWork {
  // the number an event script gave it, -1 without one
  s8 ID;
  s8 STATE;
  u8 ALPHA;
  u8 STYLE;
  s16 ELAPSED;
  s16 FADE_IN;
  s16 HOLD;
  s16 FADE_OUT;
  s16 X;
  s16 Y;
  // how much wider than its text the plate is, on the world map
  s16 WIDTH;
  const char *MESSAGE_KEY;
  u8 ON_WORLD_MAP;
} TimedMessageWork;

PROC_VIEW(TimedMessageProc, TimedMessageWork)

#endif
