#include "m2c/m2c_prelude.h"
#include "game/event/talk_script.h"
#include "game/proto/proc.h"
#include "game/proto/event_functions.h"
#include "game/proto/talk_face_name.h"
#include "game/system/game_flags.h"
#include "game/event/talk_state.h"
#include "game/event/talk_dialog.h"

void MapViewRelease(void);

// takes the talk that runs away at once with everything in it
void TalkClose(void) {
  TalkDialogProc *TALK;

  TALK = (TalkDialogProc *)ProcFind(TALK_SCRIPT);
  if (TALK != NULL) {
    close_windows(TALK);
    close_faces(TALK);
    TALK->W.TEXT = 0;
    if (TALK_SCENE_BACKGROUND != NULL) {
      RectKill(TALK_SCENE_BACKGROUND);
      TALK_SCENE_BACKGROUND = NULL;
    }
    if (TALK->W.BACKGROUND != NULL) {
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
    ProcEnd((Proc802B0BB8 *)TALK);
  }
}
