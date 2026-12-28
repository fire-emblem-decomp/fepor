#include "m2c/m2c_prelude.h"
#include "game/proto/model_functions.h"
#include "game/model/model_record_names.h"
#include "game/proto/module_release.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/file_cache.h"

// lets go of a model. its last user takes the functions off its materials
void ModelRelease(void *MODEL) {
  if (CacheGetUsers(ModuleGetHeader(MODEL)) <= 1) {
    ModelRemoveCallback(MODEL, 0, 0);
  }
  ModuleRelease(MODEL);
}
