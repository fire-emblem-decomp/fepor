#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/GActor.h"
#include "game/proto/GMaterial.h"
#include "game/model/model_record_names.h"
#include "game/map/current_map.h"
#pragma use_lmw_stmw on

// puts a function on the material NAME of every kind of building with the WANTED flags, or on all of their materials for
// NULL. returns the last kind that has it
void *MapAddMaterialCallback(void *OBJECT, sptr NAME, sptr FUNCTION, s32 WANTED, s32 UNWANTED, s32 LAST) {
  Obj8037554C *MAP = (Obj8037554C *)OBJECT;
  Info8037554C *RESULT = NULL;
  Info8037554C *KIND;
  s32 i = 0;
  KIND = MAP->KINDS;
  for (; i < MAP->KIND_COUNT; i++, KIND++) {
    u32 FLAGS = KIND->FLAGS;
    GNode *MODEL = &KIND->MDL;
    if (!(FLAGS & UNWANTED) && WANTED == (WANTED & FLAGS)) {
      if (ModelAddCallback(ActorGetModel(MODEL), (char *)NAME, (void *)FUNCTION, LAST)) {
        RESULT = KIND;
      }
    }
  }
  return RESULT;
}
