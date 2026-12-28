// the process "ProgressiveMessageProc", which tells what mode the picture has now (progressive_prompt.c)
#ifndef GAME_PROGRESSIVE_MESSAGE_WORK_H
#define GAME_PROGRESSIVE_MESSAGE_WORK_H

#include "game/system/proc_view.h"

// PHASE
#define VIDEO_MESSAGE_COMES 0
#define VIDEO_MESSAGE_STAYS 1
#define VIDEO_MESSAGE_GOES 2

typedef struct VideoMessageWork {
  u8 PHASE;
  // its key in the messages of MODULE
  char *MESSAGE;
  s16 X;
  s16 Y;
  s16 DEPTH;
  s16 WIDTH;
  s16 HEIGHT;
  struct Hdr80375060 *MODULE;
} VideoMessageWork;

PROC_VIEW(ProgressiveMessageProc, VideoMessageWork)

#endif
