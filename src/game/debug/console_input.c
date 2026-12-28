#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#pragma cplusplus on
#include "game/debug/console_record.h"

#define CONSOLE_PAGE 8

extern "C" {
// the buttons for the debug console: r hides or shows it, the d-pad looks through its text by lines, or by pages to the left and
// right, and the stick moves the text
void ConsoleInput(u16 BUTTONS, s8 STICK) {
  s32 TOP;
  s32 OLDEST;
  s32 i;
  s32 j;
  if (BUTTONS & 0x10) {
    lbl_803753A0->HIDDEN = !lbl_803753A0->HIDDEN;
  }
  if (lbl_803753A0->SCROLLED) {
    lbl_803753A0->BASELINE -= STICK / 8;
    if (lbl_803753A0->BASELINE < 0x10) {
      lbl_803753A0->BASELINE = 0x10;
    }
    if (lbl_803753A0->BASELINE > lbl_803753A0->HEIGHT - 0x10) {
      lbl_803753A0->BASELINE = lbl_803753A0->HEIGHT - 0x10;
    }
  }
  if (!(BUTTONS & 0xF)) {
    return;
  }
  if (lbl_803753A0->SCROLLED) {
    TOP = lbl_803753A0->LINE_AT - lbl_803753A0->LINES_SHOWN;
    OLDEST = lbl_803753A0->LAST_LINE - lbl_803753A0->LINES;
    if (TOP < 0) {
      TOP = 0;
    }
    if ((BUTTONS & 8) && TOP > 0 && TOP > OLDEST) {
      lbl_803753A0->LINE_AT--;
    }
    if (BUTTONS & 4) {
      lbl_803753A0->LINE_AT++;
      if (lbl_803753A0->LINE_AT == lbl_803753A0->LAST_LINE) {
        lbl_803753A0->SCROLLED = 0;
      }
    }
    if (BUTTONS & 1) {
      for (i = 0; i < CONSOLE_PAGE; i++) {
        if (TOP > 0 && TOP > OLDEST) {
          lbl_803753A0->LINE_AT--;
        }
      }
    }
    if (BUTTONS & 2) {
      for (j = 0; j < CONSOLE_PAGE; j++) {
        lbl_803753A0->LINE_AT++;
        if (lbl_803753A0->LINE_AT == lbl_803753A0->LAST_LINE) {
          lbl_803753A0->SCROLLED = 0;
        }
      }
    }
  } else if (BUTTONS & 8) {
    lbl_803753A0->SCROLLED = 1;
    lbl_803753A0->LINE_AT = lbl_803753A0->LAST_LINE - 1;
  }
}
}
