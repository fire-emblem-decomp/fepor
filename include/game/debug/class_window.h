#ifndef GAME_CLASS_WINDOW_H
#define GAME_CLASS_WINDOW_H

#include "game/debug/tool_window_lists.h"

// the list of models of the battle preview, "ztool/win1.dbx"

#ifdef __MWERKS__
typedef struct {
  Menu800D7AA0 PREFIX;
  struct ListBox800DDC34 *LIST;
  struct Widget8011DB70 *LIGHT_BOX;  // whether the light falls on the model
  struct Win800E4ED4 *OK;
  struct Win800E4ED4 *CANCEL;
} G80375B40;

PORT_LAYOUT(G80375B40NativeLayout, PORT_OFFSET(G80375B40, LIST) == 0x424 &&
  sizeof(G80375B40) == 0x434)
#else
typedef struct G80375B40 G80375B40;

#if defined(__cplusplus)
PORT_CPP_BEGIN
struct G80375B40 : Menu800D7AA0 {
  void v1(u32 HELD, u32 PRESSED, u32 REPEAT) override;
#else
struct G80375B40 {
  Menu800D7AA0 BASE;
#endif
  struct ListBox800DDC34 *LIST;
  struct Widget8011DB70 *LIGHT_BOX;
  struct Win800E4ED4 *OK;
  struct Win800E4ED4 *CANCEL;
};
#ifdef __cplusplus
PORT_CPP_END
#endif
#endif

PORT_C_BEGIN
extern G80375B40 *CLASS_WIN;
PORT_C_END

#endif
