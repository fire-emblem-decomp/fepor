#ifndef GAME_CARD_PROMPT_WORK_H
#define GAME_CARD_PROMPT_WORK_H

#include "game/system/proc_view.h"

// what vm_MCResult answers: the results of the card library and, from -64 down, the game's own
typedef enum CardStatus {
  CARD_STATUS_OK = 0,
  CARD_STATUS_BUSY = -1,
  CARD_STATUS_WRONG_DEVICE = -2,
  CARD_STATUS_NO_CARD = -3,
  CARD_STATUS_NO_FILE = -4,
  CARD_STATUS_IO_ERROR = -5,
  CARD_STATUS_BROKEN = -6,
  CARD_STATUS_OTHER_ENCODING = -13,
  // not the card the game was loaded from
  CARD_STATUS_OTHER_CARD = -64,
  CARD_STATUS_SECTOR_SIZE = -65,
  // the card is fine, a save or the system record on it was damaged and is gone
  CARD_STATUS_SAVE_LOST = -66,
  CARD_STATUS_FATAL = -128
} CardStatus;

// the screen that writes the suspend save
typedef struct CardPrompt80290D58Work {
  s32 CARD_STATUS;
  char *MESSAGE;
  s16 ALPHA;
  s16 ALPHA_STEP;
} CardPrompt80290D58Work;

PROC_VIEW(CardPrompt80290D58Proc, CardPrompt80290D58Work)
PORT_LAYOUT(CardPrompt80290D58WorkLayout,
  PORT_OFFSET(CardPrompt80290D58Proc, W.CARD_STATUS) == 0x30 &&
  PORT_OFFSET(CardPrompt80290D58Proc, W.MESSAGE) == 0x34 &&
  PORT_OFFSET(CardPrompt80290D58Proc, W.ALPHA) == 0x38 &&
  PORT_OFFSET(CardPrompt80290D58Proc, W.ALPHA_STEP) == 0x3a)

#endif
