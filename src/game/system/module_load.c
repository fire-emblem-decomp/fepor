#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/proto/system_functions_apart.h"

// loads a module without any flags
void *ModuleLoad(const char *PATH) {
  return ModuleLoadWithFlags((char *)PATH, 0);
}
