// how far a step brought a conversation (TalkReadStep, TalkReadFaceCode and TalkSayNext)
#ifndef GAME_TALK_STEP_H
#define GAME_TALK_STEP_H

typedef enum TalkStep {
  TALK_STEP_ENDED,
  // a code was read, the next step can follow at once
  TALK_STEP_CODE,
  // nothing more in this tick
  TALK_STEP_WAIT,
  TALK_STEP_LETTER
} TalkStep;

#endif
