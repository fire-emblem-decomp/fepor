#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/database_tables.h"

// a skill (SkillData), by its SkillId
void *SkillGet(u8 SKILL) {
  return &lbl_80375488[SKILL];
}
