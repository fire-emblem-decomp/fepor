#ifndef GAME_SOUND_TEST_MENUS_H
#define GAME_SOUND_TEST_MENUS_H

#ifdef __MWERKS__
typedef struct {
  void *x0;
  void *x4;
} Obj80375DE4;

PORT_C_BEGIN
extern Obj80375DE4 lbl_80375DE4;
extern Obj80375DE4 lbl_80375DF4;
PORT_C_END
#else
#include "game/debug/sound_test_items.h"

PORT_C_BEGIN
extern Menu8028E500 lbl_80375DE4;
extern Menu8029CB80 lbl_80375DF4;
PORT_C_END
#endif

#endif
