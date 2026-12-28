// the process "E_JBSeq", the screen that links with an older game on a game boy advance (joy_boot.c)
#ifndef GAME_GBA_LINK_WORK_H
#define GAME_GBA_LINK_WORK_H

#include "game/system/proc_view.h"
#include "game/save/card_message_box.h"

typedef struct JoyBootSequenceWork {
  u8 PAD[0x20];
  MessageBox *WINDOW;
  // ticks without progress
  u8 FRAMES;
} JoyBootSequenceWork;

PROC_VIEW(JoyBootSequenceProc, JoyBootSequenceWork)

#endif
