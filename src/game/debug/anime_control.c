#include "m2c/m2c_prelude.h"
#include "game/widget/caption_widget.h"
#include "game/widget/list_box_record.h"
#include "game/widget/actor_record.h"
#include "game/widget/layout_items.h"
#include "game/widget/drop_box_record.h"
#include "game/debug/anime_control_window.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/debug_functions.h"
#include "game/proto/widget_functions.h"
#include "game/proto/battle_preview.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings before those of this file, in the original's order. the function itself is stripped
static void tu_pool_lbl_8027BD88(const char **P) {
  P[0] = "%d";
  P[1] = "ztool/";
  P[2] = "win3.dbx";
  P[3] = "win3";
  P[4] = "AnimeSlider";
  P[5] = "PlayBtn";
  P[6] = "StopBtn";
  P[7] = "NextBtn";
  P[8] = "PrevBtn";
  P[9] = "CancelBtn";
  P[10] = "TagBtn";
  P[11] = "RecieveTag";
  P[12] = "FrameCnt";
  P[13] = "FrameTotal";
  P[14] = "";
  P[15] = "string constructor: n > max_size\012";
  P[16] = "basic_string::length error.  Resizing out of range\012";
  P[17] = "Memory allocation failure";
}

#pragma cplusplus on
#include "game/str_lifecycle.h"
#include "game/debug/tool_window.h"
#include "game/proto/actor_widget.h"
#include "game/proto/anime_control.h"

extern "C" {
#ifdef PORT_GAME_SDK
int sprintf(char *TEXT, const char *FORMAT, ...);
#endif
#ifdef __MWERKS__
extern u8 ANIME_CONTROL_VTABLE[];
#else
PORT_CPP_BEGIN
inline Str ActorWidgetGetTagName(void *ACTOR) {
  StrRaw TAG;
  ActorWidgetGetTagName(&TAG, ACTOR);
  return port_str_adopt(TAG);
}
PORT_CPP_END
#endif

static inline void *raw_of(const Str &TEXT) {
  return (void *)&TEXT;
}

#pragma force_active on

// the slider follows the motion while it plays, and the motion follows the slider while it stands. the numbers beside it are the frame
// and the length
void AnimeControlUpdate(G80375B70 *SCREEN, s32 ARG1) {
  char NUMBER[0x10];

  SCREEN->ACTOR = (Actor800E68A4 *)PreviewGetActor();
  if (SCREEN->ACTOR != NULL) {
    if (ActorWidgetIsPlaying(SCREEN->ACTOR)) {
      SCREEN->SLIDER->MAXIMUM = ActorWidgetGetMotionTicks(SCREEN->ACTOR);
      SCREEN->SLIDER->VALUE = ActorWidgetGetTick(SCREEN->ACTOR);
      sprintf(NUMBER, "%d", SCREEN->SLIDER->VALUE);
      CaptionSetText(SCREEN->FRAME_COUNT, raw_of(Str(NUMBER)));
      sprintf(NUMBER, "%d", SCREEN->SLIDER->MAXIMUM);
      CaptionSetText(SCREEN->FRAME_TOTAL, raw_of(Str(NUMBER)));
    } else {
      ActorWidgetSetTick(SCREEN->ACTOR, SCREEN->SLIDER->VALUE, 1);
      sprintf(NUMBER, "%d", SCREEN->SLIDER->VALUE);
      CaptionSetText(SCREEN->FRAME_COUNT, raw_of(Str(NUMBER)));
    }
    CaptionSetText(SCREEN->RECEIVE_TAG, raw_of(ActorWidgetGetTagName(SCREEN->ACTOR)));
  }
}

void *AnimeControlCreate(void *STORAGE, Layout800E8D50 *LAYOUT, s32 X, s32 Y) {
  G80375B70 *SCREEN = TOOL_WINDOW(G80375B70, STORAGE);
  Menu800D7AA0 *BASE = TOOL_BASE(SCREEN);

  ToolWinCreate(BASE, LAYOUT, X, Y, StrConcatChars(Str("ztool/"), "win3.dbx"), Str("win3"));
  TOOL_SET_VTABLE(SCREEN, ANIME_CONTROL_VTABLE);
  SCREEN->SLIDER = TOOL_CONTROL(Slider800EE8FC, SCREEN, "AnimeSlider");
  SCREEN->PLAY = TOOL_CONTROL(Win800E4ED4, SCREEN, "PlayBtn");
  SCREEN->STOP = TOOL_CONTROL(Win800E4ED4, SCREEN, "StopBtn");
  SCREEN->NEXT = TOOL_CONTROL(Win800E4ED4, SCREEN, "NextBtn");
  SCREEN->PREVIOUS = TOOL_CONTROL(Win800E4ED4, SCREEN, "PrevBtn");
  BASE->B_BUTTON = SCREEN->CANCEL = TOOL_CONTROL(Win800E4ED4, SCREEN, "CancelBtn");
  SCREEN->TAG = TOOL_CONTROL(Win800E4ED4, SCREEN, "TagBtn");
  SCREEN->RECEIVE_TAG = TOOL_CONTROL(Widget800DBB84, SCREEN, "RecieveTag");
  SCREEN->FRAME_COUNT = TOOL_CONTROL(Widget800DBB84, SCREEN, "FrameCnt");
  SCREEN->FRAME_TOTAL = TOOL_CONTROL(Widget800DBB84, SCREEN, "FrameTotal");
  TOOL_BUTTON(SCREEN->SLIDER)->ON_CLICK = AnimeControlSliderClick;
  SCREEN->PLAY->ON_CLICK = AnimeControlPlay;
  SCREEN->STOP->ON_CLICK = AnimeControlStop;
  SCREEN->NEXT->ON_CLICK = AnimeControlNext;
  SCREEN->NEXT->ON_HOLD = AnimeControlNextHeld;
  SCREEN->PREVIOUS->ON_CLICK = AnimeControlPrevious;
  SCREEN->PREVIOUS->ON_HOLD = AnimeControlPreviousHeld;
  SCREEN->TAG->ON_CLICK = AnimeControlTag;
  SCREEN->CANCEL->ON_CLICK = AnimeControlCancel;
  CaptionSetText(SCREEN->RECEIVE_TAG, raw_of(Str("")));
  BASE->BUTTONS[0][0] = SCREEN->PLAY;
  BASE->BUTTONS[0][1] = SCREEN->STOP;
  BASE->BUTTONS[0][2] = SCREEN->NEXT;
  BASE->BUTTONS[0][3] = SCREEN->PREVIOUS;
  BASE->BUTTONS[0][4] = SCREEN->TAG;
  BASE->FOCUS = SCREEN->PLAY;
  ChildWindowTakeFocus(BASE->FOCUS);
  return SCREEN;
}

}
#pragma force_active off
