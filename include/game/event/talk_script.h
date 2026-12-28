#ifndef GAME_TALK_SCRIPT_H
#define GAME_TALK_SCRIPT_H

#include "game/system/proc_record.h"

// the labels of E_Talk
typedef enum TalkLabel {
  TALK_AT_FADE_IN,
  TALK_AT_SAY,
  // stands still until TalkResume or a neighbour of it
  TALK_AT_HOLD,
  TALK_AT_FADE_OUT,
  TALK_AT_END
} TalkLabel;

PORT_C_BEGIN
extern ProcWord TALK_SCRIPT[32];
PORT_C_END

#endif
