#ifndef GAME_SCE_VIEWER_OBJECTS_H
#define GAME_SCE_VIEWER_OBJECTS_H

#include "game/event/rect_record.h"

#ifdef __MWERKS__
typedef struct Obj80375D4C {
  void *a;
  void *vt;
} Obj80375D4C;
#endif

PORT_C_BEGIN
// the picture the scene viewer shows
extern struct T_80109490 *SCE_PICTURE;
#ifdef __MWERKS__
extern Obj80375D4C SCE_MENU;
#endif
PORT_C_END

#endif
