// the process "ProgressiveProc", which asks for the progressive mode (progressive_prompt.c)
#ifndef GAME_PROGRESSIVE_PROMPT_WORK_H
#define GAME_PROGRESSIVE_PROMPT_WORK_H

#include "game/system/proc_view.h"

typedef struct VideoPromptWork {
  // the messages
  struct Hdr80375060 *MODULE;
  // the heap that was in use, and that of the logos, where the prompt has its files
  s32 PREVIOUS_HEAP;
  s32 LOGO_HEAP;
} VideoPromptWork;

PROC_VIEW(ProgressivePromptProc, VideoPromptWork)

#endif
