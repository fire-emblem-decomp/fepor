#ifndef GAME_EVENT_PAD_H
#define GAME_EVENT_PAD_H
#include "game/system/game_flags.h"

// while an event plays the pad belongs to its script
static inline u8 event_has_input(void) {
  u8 HAS = 0;
  if ((lbl_803753B0 & EVENT_SUSPENDED) && !(lbl_803753B0 & EVENT_PLAYER_PAD)) HAS = 1;
  return HAS;
}

#endif
