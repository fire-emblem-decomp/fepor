#include "m2c/m2c_prelude.h"
#include "game/proto/proc.h"
#include "game/proto/event_functions.h"
#include "game/event/lesson_choice.h"

// goes to the label of what the player picked in the menu of a lesson
void LessonMenuChoose(Proc802B0BB8 *PROCESS) {
  ProcGoto(PROCESS, LESSON_CHOICE);
}
