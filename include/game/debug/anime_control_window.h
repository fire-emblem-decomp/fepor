#ifndef GAME_ANIME_CONTROL_WINDOW_H
#define GAME_ANIME_CONTROL_WINDOW_H

#include "game/debug/tool_window_lists.h"
struct Slider800EE8FC;

// the window that plays the animation of the model in the battle preview, "ztool/win3.dbx": a slider with the frame, the buttons, and the
// tag of the frame

#ifdef __MWERKS__
typedef struct {
  Menu800D7AA0 PREFIX;
  struct Slider800EE8FC *SLIDER;
  struct Win800E4ED4 *PLAY, *STOP, *NEXT, *PREVIOUS, *TAG, *CANCEL;
  void *ACTOR;  // the model the preview shows, an Actor800E68A4
  struct Widget800DBB84 *RECEIVE_TAG, *FRAME_COUNT, *FRAME_TOTAL;
  s32 HOLD_TICKS;  // ticks until a held button counts again
} G80375B70;

PORT_LAYOUT(G80375B70NativeLayout, PORT_OFFSET(G80375B70, SLIDER) == 0x424 &&
  sizeof(G80375B70) == 0x454)
#else
typedef struct G80375B70 G80375B70;

#if defined(__cplusplus)
PORT_CPP_BEGIN
struct G80375B70 : Menu800D7AA0 {
#else
struct G80375B70 {
  Menu800D7AA0 BASE;
#endif
  struct Slider800EE8FC *SLIDER;
  struct Win800E4ED4 *PLAY;
  struct Win800E4ED4 *STOP;
  struct Win800E4ED4 *NEXT;
  struct Win800E4ED4 *PREVIOUS;
  struct Win800E4ED4 *TAG;
  struct Win800E4ED4 *CANCEL;
  struct Actor800E68A4 *ACTOR;
  struct Widget800DBB84 *RECEIVE_TAG;
  struct Widget800DBB84 *FRAME_COUNT;
  struct Widget800DBB84 *FRAME_TOTAL;
  s32 HOLD_TICKS;
};
#ifdef __cplusplus
PORT_CPP_END
#endif
#endif

PORT_C_BEGIN
extern G80375B70 *ANIME_CONTROL;
PORT_C_END

#endif
