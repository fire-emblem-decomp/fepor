#include "m2c/m2c_prelude.h"
#include "game/battle/camera_anime_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/game_new.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/battle_functions.h"
#include "game/battle/camera_anime_widget.h"
#ifdef __MWERKS__
void __dt__3StrFv(void *TEXT, s32 FLAGS);
void __dl__FPv(void *BLOCK);
#endif
#ifndef __MWERKS__
#pragma cplusplus on
#endif

// the destructor of a camera movement
PORT_C_ENTRY void *CameraAnimeDestroy(u8 *OBJECT, s16 FLAGS) {
#ifdef __MWERKS__
  if (OBJECT != NULL) {
    Widget801CE440 *ANIMATION = (Widget801CE440 *)OBJECT;
    ANIMATION->BASE.VT = VTABLE_ADDRESS_8028E1BC(lbl_802A2550);
    __dt__3StrFv(&ANIMATION->FOLDER, -1);
    __dt__3StrFv(&ANIMATION->CAPTION, -1);
    if (&ANIMATION->KEYS != NULL) {
      if (&ANIMATION->KEYS != NULL) {
        CameraKeysDestroy(&ANIMATION->KEYS, 0);
      }
    }
    WidgetDestroy(OBJECT, 0);
    if (FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
#else
  Widget801CE440 *ANIMATION = static_cast<Widget801CE440 *>(static_cast<void *>(OBJECT));
  if (FLAGS > 0) {
    delete ANIMATION;
  } else if (ANIMATION != NULL) {
    ANIMATION->~Widget801CE440();
  }
#endif
  return OBJECT;
}
