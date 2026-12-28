#ifndef GAME_TAG_WINDOW_H
#define GAME_TAG_WINDOW_H

#include "game/debug/tool_window_lists.h"

#ifdef __MWERKS__
typedef struct G80375BC0 {
  Menu800D7AA0 PREFIX;
  void *TAG_LIST;
  struct Win800E4ED4 *OK, *CANCEL;
} G80375BC0;

PORT_LAYOUT(G80375BC0NativeLayout, PORT_OFFSET(G80375BC0, TAG_LIST) == 0x424 &&
  sizeof(G80375BC0) == 0x430)
#else
typedef struct G80375BC0 G80375BC0;

#if defined(__cplusplus)
PORT_CPP_BEGIN
struct G80375BC0 : Menu800D7AA0 {
#else
struct G80375BC0 {
  Menu800D7AA0 BASE;
#endif
  struct ListBox800DDC34 *TAG_LIST;
  struct Win800E4ED4 *OK;
  struct Win800E4ED4 *CANCEL;
};
#ifdef __cplusplus
PORT_CPP_END
#endif
#endif

PORT_C_BEGIN
extern G80375BC0 *lbl_80375BC0;
PORT_C_END

#endif
