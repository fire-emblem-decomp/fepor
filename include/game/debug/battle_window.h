#ifndef GAME_BATTLE_WINDOW_H
#define GAME_BATTLE_WINDOW_H

#include "game/debug/tool_window_lists.h"

#ifdef __MWERKS__
typedef struct G80375B68 {
  Menu800D7AA0 PREFIX;
  struct Widget8011DB70 *CLASS_BOX[3];
  struct Widget8011DB70 *TEX_BOX[3];
  struct Widget8011DB70 *WEAPON_BOX[3];
  struct Widget8011DB70 *TERRAIN_BOX;
  struct Widget8011DB70 *BGM_BOX;
  struct Widget8011DB70 *SKY_BOX;
  struct Widget8011DB70 *ACTION_BOX[4];
  struct Widget8011DB70 *RETURN_FLAG;
  struct Widget8011DB70 *LIGHT_FLAG;
  struct Widget8011DB70 *DISTANCE_BOX;
  struct Widget8011DB70 *QUAKE_BOX;
  struct Widget8011DB70 *CLASS_CHG_BOX;
  struct ListBox800DDC34 *SEQ_LIST;
  struct Win800E4ED4 *ADD, *REMOVE, *CLEAR, *OK, *CANCEL;
} G80375B68;

PORT_LAYOUT(G80375B68NativeLayout, PORT_OFFSET(G80375B68, CLASS_BOX) == 0x424 &&
  sizeof(G80375B68) == 0x490)
#else
typedef struct G80375B68 G80375B68;

#if defined(__cplusplus)
PORT_CPP_BEGIN
struct G80375B68 : Menu800D7AA0 {
#else
struct G80375B68 {
  Menu800D7AA0 BASE;
#endif
  struct Widget8011DB70 *CLASS_BOX[3];
  struct Widget8011DB70 *TEX_BOX[3];
  struct Widget8011DB70 *WEAPON_BOX[3];
  struct Widget8011DB70 *TERRAIN_BOX;
  struct Widget8011DB70 *BGM_BOX;
  struct Widget8011DB70 *SKY_BOX;
  struct Widget8011DB70 *ACTION_BOX[4];
  struct Widget8011DB70 *RETURN_FLAG;
  struct Widget8011DB70 *LIGHT_FLAG;
  struct Widget8011DB70 *DISTANCE_BOX;
  struct Widget8011DB70 *QUAKE_BOX;
  struct Widget8011DB70 *CLASS_CHG_BOX;
  struct ListBox800DDC34 *SEQ_LIST;
  struct Win800E4ED4 *ADD;
  struct Win800E4ED4 *REMOVE;
  struct Win800E4ED4 *CLEAR;
  struct Win800E4ED4 *OK;
  struct Win800E4ED4 *CANCEL;
};
#ifdef __cplusplus
PORT_CPP_END
#endif
#endif

PORT_C_BEGIN
extern G80375B68 *BATTLE_WIN;
PORT_C_END

#endif
