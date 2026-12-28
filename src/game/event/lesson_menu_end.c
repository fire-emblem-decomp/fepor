#include "m2c/m2c_prelude.h"
#include "game/proto/fade.h"
#include "game/proto/event_functions.h"
#include "game/system/game_flags.h"
#include "game/event/lesson_menu_work.h"

// the menu of a lesson has closed, the lesson goes on with the flags it had
void LessonMenuEnd(Proc802B0BB8 *PROCESS) {
  PauseToggle(PROCESS);
  lbl_803753B0 = PROC_VIEW_OF(ProcSel, PROCESS)->W.FLAGS;
}
