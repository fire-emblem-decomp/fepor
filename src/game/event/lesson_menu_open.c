#include "m2c/m2c_prelude.h"
#include "game/proto/proc.h"
#include "game/proto/menu.h"
#include "game/proto/fade.h"
#include "game/proto/event_functions.h"
#include "game/event/lesson_menu_object.h"
#include "game/system/game_flags.h"
#include "game/event/lesson_take_pad_script.h"
#include "game/event/lesson_choice.h"
#include "game/event/lesson_menu_work.h"

// stops the lesson and opens its menu. until the player picks something it counts as cancelled
void LessonMenuOpen(Proc802B0BB8 *PROCESS) {
  PROC_VIEW_OF(ProcSel, PROCESS)->W.FLAGS = lbl_803753B0;
  PauseToggle(PROCESS);
  LESSON_CHOICE = LESSON_MENU_CANCELLED;
#ifdef __MWERKS__
  MenuOpen(&LESSON_MENU, PROCESS, 0);
#else
  port_open_80339E48(PROCESS);
#endif
  ProcStart(LESSON_TAKE_PAD_SCRIPT, PROCESS);
}
