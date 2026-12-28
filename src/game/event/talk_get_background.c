#include "m2c/m2c_prelude.h"
#include "game/event/talk_script.h"
#include "game/event/talk_work.h"
#include "game/proto/proc.h"
#include "game/proto/event_functions.h"

// the background of the talk that runs, the picture that goes by the name "TBG"
void *TalkGetBackground(char *UNUSED_ARGUMENT) {
  void *TALK = ProcFind(TALK_SCRIPT);
  void *RECT;
  if (TALK != NULL) {
    RECT = ((TalkDialogProc *)TALK)->W.BACKGROUND;
    if (RECT != NULL) {
      return RECT;
    }
  }
  return NULL;
}
