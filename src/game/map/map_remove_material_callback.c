#include "m2c/m2c_prelude.h"
#include "game/proto/model_functions.h"
#include "game/model/model_record_names.h"
#include "game/map/current_map.h"
#include "game/proto/GActor.h"

#pragma use_lmw_stmw on
// takes a function back that MapAddMaterialCallback has put on a material
void MapRemoveMaterialCallback(Obj8037554C *MAP, sptr NAME, sptr FUNCTION) {
  Info8037554C *KIND = MAP->KINDS;
  s32 i;
  for (i = 0; i < MAP->KIND_COUNT; i++, KIND++) {
    ModelRemoveCallback(ActorGetModel(&KIND->MDL), (char *)NAME, FUNCTION);
  }
}
