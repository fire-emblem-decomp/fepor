#ifndef GAME_ANIME_WINDOW_H
#define GAME_ANIME_WINDOW_H

#include "game/debug/tool_window_lists.h"

// the list of animations of the model in the battle preview, "ztool/win2.dbx". "ok" plays one once, "loop" over and over

#ifdef __MWERKS__
typedef struct G80375B50 {
  Menu800D7AA0 PREFIX;
  struct ListBox800DDC34 *LIST;
  struct Win800E4ED4 *OK;
  struct Win800E4ED4 *LOOP;
  struct Win800E4ED4 *CANCEL;
} G80375B50;

PORT_LAYOUT(G80375B50NativeLayout, PORT_OFFSET(G80375B50, LIST) == 0x424 &&
  sizeof(G80375B50) == 0x434)
#else
typedef struct G80375B50 G80375B50;

#if defined(__cplusplus)
PORT_CPP_BEGIN
struct G80375B50 : Menu800D7AA0 {
  void v1(u32 HELD, u32 PRESSED, u32 REPEAT) override;
#else
struct G80375B50 {
  Menu800D7AA0 BASE;
#endif
  struct ListBox800DDC34 *LIST;
  struct Win800E4ED4 *OK;
  struct Win800E4ED4 *LOOP;
  struct Win800E4ED4 *CANCEL;
};
#ifdef __cplusplus
PORT_CPP_END
#endif
#endif

PORT_C_BEGIN
extern G80375B50 *ANIME_WIN;
PORT_C_END

#endif
