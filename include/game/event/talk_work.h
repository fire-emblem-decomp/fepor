#ifndef GAME_TALK_WORK_H
#define GAME_TALK_WORK_H

#include "game/system/proc_view.h"
#include "game/event/talk_window_work.h"
#include "game/event/face_work.h"

// E_Talk, a conversation. its text has codes that begin with $ (TalkReadStep reads them)
typedef struct TalkDialogWork {
  // what is still to be said
  char *TEXT;
  // the windows at the four places, and the one that is written to
  TalkWindowProc *WINS[4];
  TalkWindowProc *WINDOW;
  FaceProc *FACES[4];
  // the picture behind it all
  Proc802B0BB8 *BACKGROUND;
  // what FaceOpen gets for the next face
  u16 FACE_FLAGS;
  // the place that speaks, -1 for none, and the one before. read unsigned by the face spawn (TalkAddFace), signed elsewhere
  union {
    s8 SPEAKER;
    u8 SPEAKER_U;
  };
  // ticks until the next letters
  u8 TICKS_LEFT;
  // whether the speaker's mouth moves, whether it did in the last tick, and whether mouths move at all
  u8 TALKS;
  u8 TALKED;
  u8 MOUTHS_MOVE;
  // it begins and ends with a fade, of a kind and a length in milliseconds
  u8 FADES;
  u8 FADE_KIND;
  union {
    s8 LAST_SPEAKER;
    u8 LAST_SPEAKER_U;
  };
  // the sound of the letters, SFX_SYS_MSG1 to 4 or 0 for none
  u8 LETTER_SOUND;
  // the name of the speaker is shown
  u8 LABEL_SHOWN;
  s16 FADE_TIME;
  u8 PAD6A[6];
} TalkDialogWork;

PROC_VIEW(TalkDialogProc, TalkDialogWork)
PORT_LAYOUT(TalkDialogWorkLayout, sizeof(TalkDialogProc) == 0x70 &&
  PORT_OFFSET(TalkDialogProc, W.TEXT) == 0x30 &&
  PORT_OFFSET(TalkDialogProc, W.WINS) == 0x34 &&
  PORT_OFFSET(TalkDialogProc, W.WINDOW) == 0x44 &&
  PORT_OFFSET(TalkDialogProc, W.FACES) == 0x48 &&
  PORT_OFFSET(TalkDialogProc, W.BACKGROUND) == 0x58 &&
  PORT_OFFSET(TalkDialogProc, W.SPEAKER) == 0x5E &&
  PORT_OFFSET(TalkDialogProc, W.TALKS) == 0x60 &&
  PORT_OFFSET(TalkDialogProc, W.MOUTHS_MOVE) == 0x62 &&
  PORT_OFFSET(TalkDialogProc, W.LAST_SPEAKER) == 0x65 &&
  PORT_OFFSET(TalkDialogProc, W.LABEL_SHOWN) == 0x67)

#endif
