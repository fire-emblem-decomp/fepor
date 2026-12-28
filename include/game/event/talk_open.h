// how a conversation begins. for the two units that open one
#ifndef GAME_TALK_OPEN_H
#define GAME_TALK_OPEN_H

#include "game/event/talk_script.h"
#include "game/event/talk_work.h"
#include "game/event/talk_log_ring.h"
#include "game/system/game_flags.h"
#include "game/event/talk_state.h"
#include "game/proto/event_functions.h"
#include "game/proto/proc.h"

// how long a fade of a talk lasts when the text doesn't say it, in milliseconds
#define TALK_FADE_TIME 267

static inline void clear_talk(void *TALK, void *TEXT) {
  ((TalkDialogProc *)TALK)->W.WINS[0] = 0;
  ((TalkDialogProc *)TALK)->W.WINS[1] = 0;
  ((TalkDialogProc *)TALK)->W.WINS[2] = 0;
  ((TalkDialogProc *)TALK)->W.WINS[3] = 0;
  ((TalkDialogProc *)TALK)->W.FACES[0] = 0;
  ((TalkDialogProc *)TALK)->W.FACES[1] = 0;
  ((TalkDialogProc *)TALK)->W.FACES[2] = 0;
  ((TalkDialogProc *)TALK)->W.FACES[3] = 0;
  ((TalkDialogProc *)TALK)->W.BACKGROUND = 0;
  ((TalkDialogProc *)TALK)->W.WINDOW = 0;
  ((TalkDialogProc *)TALK)->W.SPEAKER = -1;
  ((TalkDialogProc *)TALK)->W.LAST_SPEAKER = -1;
  ((TalkDialogProc *)TALK)->W.TEXT = TEXT;
  ((TalkDialogProc *)TALK)->W.TICKS_LEFT = 1;
  ((TalkDialogProc *)TALK)->W.FADE_TIME = TALK_FADE_TIME;
  ((TalkDialogProc *)TALK)->W.FADES = 0;
  ((TalkDialogProc *)TALK)->W.FACE_FLAGS = 0x82;
  ((TalkDialogProc *)TALK)->W.TALKED = 0;
  ((TalkDialogProc *)TALK)->W.TALKS = 0;
  ((TalkDialogProc *)TALK)->W.MOUTHS_MOVE = 1;
  TalkLogBeginTalk(&TALK_LOG);
  ((TalkDialogProc *)TALK)->W.LETTER_SOUND = 1;
}

#endif
