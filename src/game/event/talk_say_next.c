#include "m2c/m2c_prelude.h"
#include "game/event/face_work.h"
#include "game/event/talk_window_work.h"
#include "game/event/talk_log_ring.h"
#include "game/event/talk_state.h"
#include "game/proto/proc.h"
#include "game/proto/talk_window.h"
#include "game/proto/event_functions.h"
#include "game/proto/talk_face_name.h"
#include "game/event/talk_dialog.h"
#include "game/event/talk_step.h"
#include "game/text/wide_letter.h"

void TalkWindowScroll(TalkWindowProc *WINDOW, void *TALK);
void TalkWindowAddLetter(TalkWindowProc *WINDOW, char LETTER);

PORT_LAYOUT(Face8011EB84Layout, PORT_OFFSET(FaceProc, W.INFO) == 0x34 &&
  PORT_OFFSET(FaceProc, W.X) == 0x38 && PORT_OFFSET(FaceProc, W.Y) == 0x3C &&
  PORT_OFFSET(FaceProc, W.PLACE) == 0x43)

// a byte of the text goes into the log and into the window
static inline void say_byte(TalkDialogProc *TALK) {
  TalkLogAddLetter(&TALK_LOG, *(u8 *)TALK->W.TEXT);
  TalkWindowAddLetter(TALK->W.WINDOW, *TALK->W.TEXT++);
}

// says the next letter with the codes in front of it (TalkStep). the window scrolls first when it is full, and opens when it is
// closed. the first letter of a speaker shows the name and lights the face up
PORT_C_ENTRY s32 TalkSayNext(TalkDialogProc *PROCESS) {
  TalkDialogProc *TALK = (TalkDialogProc *)PROCESS;
  FaceProc *SPEAKER;
  FaceProc *FACE;

again:
  switch ((u8)TalkReadStep(TALK, &TALK->W.TEXT, TALK_STATE[1]++)) {
  case TALK_STEP_ENDED:
    ProcWake(PROC_OF(TALK));
    return TALK_STEP_ENDED;
  case TALK_STEP_CODE:
    goto again;
  case TALK_STEP_WAIT:
    return TALK_STEP_WAIT;
  case TALK_STEP_LETTER:
    break;
  }
  if (TalkWindowIsFull(TALK->W.WINDOW)) {
    TalkWindowScroll(TALK->W.WINDOW, TALK);
    return TALK_STEP_WAIT;
  }
  if (TALK->W.WINDOW->W.ALPHA == 0) {
    TalkWindowShow(TALK->W.WINDOW, TALK);
    return TALK_STEP_WAIT;
  }
  SPEAKER = speaker_face(TALK);
  if (SPEAKER != NULL) {
    TalkLogSetSpeaker(&TALK_LOG, PORT_BPTR(char, SPEAKER->W.INFO->ID));
    if (TALK->W.LABEL_SHOWN == 0) {
      TALK->W.LABEL_SHOWN = 1;
      FaceNameOpen(PORT_BPTR(char, SPEAKER->W.INFO->ID), SPEAKER->W.X, SPEAKER->W.Y, TALK);
      if (TALK->W.LAST_SPEAKER != TALK->W.SPEAKER) {
        s32 i;
        TALK->W.LAST_SPEAKER = TALK->W.SPEAKER;
        for (i = 0; i < TALK_PLACES; i++) {
          FACE = TALK->W.FACES[i];
          if (FACE != NULL) {
            if (FACE->W.PLACE == TALK->W.SPEAKER) {
              FaceSetBrightness(TALK->W.FACES[i], face_brightness(TALK));
            } else {
              FaceSetBrightness(TALK->W.FACES[i], face_brightness(TALK) - SILENT_FACE_SHADE);
            }
          }
        }
      }
    }
  }
  if (!is_wide_letter((const u8 *)TALK->W.TEXT)) {
    say_byte(TALK);
  } else {
    say_byte(TALK);
    say_byte(TALK);
  }
  TALK->W.TALKS = TALK->W.MOUTHS_MOVE;
  return TALK_STEP_LETTER;
}
