#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/proto/ident_base.h"

void *SkillGetBySID(const char *SID) {
  return (void *)IdentFind(SID);
}
