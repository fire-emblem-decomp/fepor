#include "m2c/m2c_prelude.h"
#include "game/event/talk_script.h"
#include "game/proto/event_functions.h"
#include "game/proto/proc.h"
#include "game/proto/fade.h"
#include "game/proto/talk_face_name.h"
#include "game/system/game_flags.h"
#include "game/event/talk_state.h"
#include "game/event/talk_log_ring.h"
#include "game/gfx/fade_modes.h"
#include "game/event/talk_dialog.h"

s32 TalkSayNext(void *TALK);
void MapViewRelease(void);

// reads what is left of the text at once and ends the talk, or holds it when the text says so. when the player has read it to its end
// already, only the end is left: the windows, faces and the background fade
void TalkSkip(TalkDialogProc *TALK) {
  while (!(TALK_STATE[0] & TALK_TEXT_ENDED)) {
    TalkSayNext(TALK);
  }
  if (TALK_STATE[0] & TALK_HELD) {
    ProcGoto(PROC_OF(TALK), TALK_AT_HOLD);
    return;
  }
  TalkLogEndTalk(&TALK_LOG);
  if ((lbl_803753B0 & TALK_SKIPPED) && TALK->W.FADES && !(lbl_803753B0 & EVENT_SKIPPED)) {
    ForceFadeStart(FADE_FROM_BLACK, 0x85);
  }
  if (lbl_803753B0 & EVENT_SILENT) {
    close_windows(TALK);
    close_faces(TALK);
    TALK->W.TEXT = 0;
    if (TALK_SCENE_BACKGROUND) {
      RectKill(TALK_SCENE_BACKGROUND);
      TALK_SCENE_BACKGROUND = NULL;
    }
    if (TALK->W.BACKGROUND) {
      ProcEnd(TALK->W.BACKGROUND);
      TALK->W.BACKGROUND = NULL;
    }
    FaceNameEnd();
    if (TALK_STATE[0] & TALK_HOLDS_MAP) {
      MapViewRelease();
      TALK_STATE[0] &= ~TALK_HOLDS_MAP;
    }
    lbl_803753B0 &= ~TALK_SKIPPED;
    TALK_STATE[0] = 0;
    ProcGoto(PROC_OF(TALK), TALK_AT_END);
    return;
  }
  if (TALK->W.FADES) {
    ProcGoto(PROC_OF(TALK), TALK_AT_FADE_OUT);
    return;
  }
  FaceNameClose();
  {
    s32 i;
    for (i = 0; i < TALK_PLACES; i++) {
      if (TALK->W.WINS[i]) {
        TalkWindowClose(TALK->W.WINS[i], TALK);
      }
    }
  }
  {
    s32 i;
    for (i = 0; i < TALK_PLACES; i++) {
      if (TALK->W.FACES[i]) {
        if (lbl_803753B0 & EVENT_SILENT) {
          FaceClose(TALK->W.FACES[i]);
        } else {
          FaceFadeOutAndEnd(TALK->W.FACES[i], TALK);
        }
      }
    }
  }
  if (TALK_SCENE_BACKGROUND) {
    // the fade counts in ticks
    RectFadeOutDelete((void *)RectFind(TALK_SCENE_BACKGROUND), (u8)(TALK->W.FADE_TIME * 60 / 1000));
  }
}
