#ifndef GAME_SCENERY_WINDOW_H
#define GAME_SCENERY_WINDOW_H

#include "game/debug/tool_window_lists.h"

#ifdef __MWERKS__
typedef struct G80375CF8 {
  Menu800D7AA0 PREFIX;
  struct Widget8011DB70 *TERRAIN_BOX;
  struct Widget8011DB70 *SKY_BOX;
  void *OBJ_BOX;
  struct Win800E4ED4 *OK;
  struct Win800E4ED4 *CANCEL;
} G80375CF8;

PORT_LAYOUT(G80375CF8NativeLayout, PORT_OFFSET(G80375CF8, TERRAIN_BOX) == 0x424 &&
  sizeof(G80375CF8) == 0x438)
#else
typedef struct G80375CF8 G80375CF8;

#if defined(__cplusplus)
PORT_CPP_BEGIN
struct G80375CF8 : Menu800D7AA0 {
#else
struct G80375CF8 {
  Menu800D7AA0 BASE;
#endif
  struct Widget8011DB70 *TERRAIN_BOX;
  struct Widget8011DB70 *SKY_BOX;
  struct Widget8011DB70 *OBJ_BOX;
  struct Win800E4ED4 *OK;
  struct Win800E4ED4 *CANCEL;
};
#ifdef __cplusplus
PORT_CPP_END
#endif
#endif

PORT_C_BEGIN
extern G80375CF8 *SCENERY_WIN;
PORT_C_END

#endif
