#include "m2c/m2c_prelude.h"
#include "game/proto/model_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/arena.h"
#include "game/model/model_record_names.h"

#ifdef PORT_GAME_SDK
s32 strcmp(const char *, const char *);
#endif

static inline void take_off(Mat80068CB4 *MATERIAL, uptr FUNCTION) {
  Mat80068CB4Cb *CALLBACKS;
  uptr OTHER;
  s32 i;
  s32 j;

  CALLBACKS = PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS);
  if (CALLBACKS == NULL) return;
  if (FUNCTION) {
    for (i = 0; i < MATERIAL_CALLBACKS; i++) {
      OTHER = (uptr)PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[i];
      if (OTHER == FUNCTION) {
        for (j = i; j < MATERIAL_CALLBACKS - 1; j++) {
          PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[j] = PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[j + 1];
        }
        PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[MATERIAL_CALLBACKS - 1] = 0;
        return;
      }
    }
  } else {
    ArenaFree((u8 *)CALLBACKS);
    PORT_SET(Mat80068CB4Cb, MATERIAL->CALLBACKS, NULL);
    PORT_SET(Mat80068CB4Cb, MATERIAL->CALLBACKS, NULL);
    PORT_SET(Mat80068CB4Cb, MATERIAL->CALLBACKS, NULL);
    MATERIAL->FLAGS &= 0x3FFF;
  }
}

#pragma use_lmw_stmw on
// takes a function off a material again (ModelAddCallback), or all of them for 0. NULL for the name means every material of the model,
// NULL for the model a material that is known by its name
void ModelRemoveCallback(Model8006CFD0 *MODEL, char *NAME, sptr FUNCTION) {
  s32 i;
  Mat80068CB4 *MATERIAL = NULL;

  if (MODEL != NULL && NAME == NULL) {
    for (i = 0; i < MODEL->nmats; i++) {
      take_off(&PORT_PTR(Mat80068CB4, MODEL->mats)[i], FUNCTION);
    }
    return;
  }
  if (MODEL == NULL) {
    MATERIAL = IdentFind(NAME);
  } else {
    for (i = 0; i < MODEL->nmats; i++) {
      if (strcmp(PORT_PTR(char, PORT_PTR(Mat80068CB4, MODEL->mats)[i].NAME), NAME) == 0) {
        MATERIAL = &PORT_PTR(Mat80068CB4, MODEL->mats)[i];
        break;
      }
    }
  }
  if (MATERIAL != NULL) {
    take_off(MATERIAL, FUNCTION);
  }
}
