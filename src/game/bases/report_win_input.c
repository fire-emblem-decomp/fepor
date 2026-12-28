#include "m2c/m2c_prelude.h"
#include "game/bases/report_scroll_steps.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#pragma cplusplus on
#include "game/bases/bases_report_window.h"

// while an event plays the pad belongs to its script
static inline u8 is_event_running(void) {
  u8 TAKEN = 0;
  if ((lbl_803753B0 & EVENT_SUSPENDED) && !(lbl_803753B0 & EVENT_PLAYER_PAD)) {
    TAKEN = 1;
  }
  return TAKEN;
}

// up and down move the report by a row when an arrow shows that there is one. V7 of its class
extern "C" void ReportWinInput(Ctor801D6884 *WINDOW) {
  s32 REPEATED;

  if (!is_event_running()) {
    REPEATED = PLAYER_PAD->trig;
    if ((s16)WINDOW->SLIDE == 0) {
      if ((REPEATED & PAD_ANY_DOWN) && WINDOW->DOWN_ARROW.SHOWN != 0) {
        WINDOW->SLIDE = STEP_DOWN;
        return;
      }
      if ((REPEATED & PAD_ANY_UP) && WINDOW->UP_ARROW.SHOWN != 0) {
        WINDOW->SLIDE = STEP_UP;
      }
    }
  }
}

#ifndef __MWERKS__
void Ctor801D6884::V7(BasesListProc *) { ReportWinInput(this); }
#endif
