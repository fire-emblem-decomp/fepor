#include "m2c/m2c_prelude.h"
#include "game/event/rect_test_script.h"
#include "game/proto/event_functions.h"
#include "game/event/rect_record.h"
#include "game/proto/proc.h"
#include "game/system/game_settings.h"

// opens the test of a picture (RectTestTick)
void RectTestOpen(void *NAME, Proc802B0BB8 *PARENT) {
  RectDebug80109490 *PROC = PROC_VIEW_OF(RectDebug80109490, ProcStartBlocking(RECT_TEST_SCRIPT, PARENT));
  PROC->W.NAME = (const char *)NAME;
}
