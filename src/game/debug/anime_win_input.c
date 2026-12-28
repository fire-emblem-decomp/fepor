#include "m2c/m2c_prelude.h"
#include "game/proto/battle_preview.h"
#include "game/system/pad_record.h"
#include "game/widget/list_box_record.h"
#include "game/debug/anime_control_window.h"
#include "game/debug/anime_window.h"
#include "game/debug/tool_window_lists.h"
#include "game/proto/debug_functions.h"
#include "game/proto/widget_functions.h"
#pragma cplusplus on
#include "game/proto/widget_functions.h"
#include "game/proto/debug_functions.h"

#ifdef __MWERKS__
#include "game/debug/vslots21.h"
#endif
extern "C" {

// the button the cursor is on, "ok" or "loop", and whether it was set before
extern s32 ANIME_WIN_ON_LOOP;
extern s8 ANIME_WIN_ON_LOOP_SET;

// the pad in the list of animations: start goes from "ok" to "loop" and back, a plays the chosen animation once or over and over, and b
// closes the window with the one that plays them. the list gets the buttons too
void AnimeWinInput(G80375B50 *SCREEN, s32 HELD, s32 PRESSED, u32 REPEAT) {
  if (ANIME_WIN_ON_LOOP_SET == 0) {
    ANIME_WIN_ON_LOOP = 0;
    ANIME_WIN_ON_LOOP_SET = 1;
  }
#ifdef __MWERKS__
  reinterpret_cast<VSlots21Pad *>(SCREEN->LIST)->v20(HELD, PRESSED, REPEAT);
#else
  SCREEN->LIST->v20(HELD, PRESSED, REPEAT);
#endif
  if (PRESSED & PAD_KEY_START) {
    if (ANIME_WIN_ON_LOOP != 0) {
      ChildWindowLoseFocus(SCREEN->LOOP);
      ChildWindowTakeFocus(SCREEN->OK);
      ANIME_WIN_ON_LOOP = 0;
    } else {
      ChildWindowLoseFocus(SCREEN->OK);
      ChildWindowTakeFocus(SCREEN->LOOP);
      ANIME_WIN_ON_LOOP = 1;
    }
  } else if (PRESSED & PAD_KEY_A) {
    if (ANIME_WIN_ON_LOOP != 0) {
      PreviewPlayMotion(ListBoxGetSelectedText(ANIME_WIN->LIST), 1);
      ToolWinShow(ANIME_CONTROL);
    } else {
      PreviewPlayMotion(ListBoxGetSelectedText(ANIME_WIN->LIST), 0);
      ToolWinShow(ANIME_CONTROL);
    }
  } else if (PRESSED & PAD_KEY_B) {
    ToolWinHide(ANIME_WIN);
    ToolWinHide(ANIME_CONTROL);
  }
}
}

#ifndef __MWERKS__
void G80375B50::v1(u32 HELD, u32 PRESSED, u32 REPEAT) {
  AnimeWinInput(this, HELD, PRESSED, REPEAT);
}
#endif
