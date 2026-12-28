#ifndef GAME_TALK_AWAY_WORK_H
#define GAME_TALK_AWAY_WORK_H

#include "game/system/proc_view.h"
#include "game/event/talk_work.h"

typedef struct TalkAwayWork {
  TalkDialogProc *DIALOG;
  s32 STATE; // (inferred)
} TalkAwayWork;

PROC_VIEW(TalkAwayProc, TalkAwayWork)

#endif
