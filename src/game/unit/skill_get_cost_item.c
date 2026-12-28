#include "m2c/m2c_prelude.h"
#include "game/system/database_tables.h"
#include "game/system/id_kinds.h"
#include "game/proto/system_functions.h"
#include "game/proto/id_get_kind.h"

// the item that is used up when a unit learns this skill, NULL if it takes none
void *SkillGetCostItem(Tbl80375488 *SKILL) {
  s32 i;

  if (SKILL->ALL_COUNT == 0) {
    return NULL;
  }
  for (i = 0; i < SKILL->ALL_COUNT; i++) {
    switch (IdGetKind(PORT_GADDR(void *, PORT_GET_BE32(&PORT_BPTR(u32, SKILL->ALL)[i])))) {
    case ID_UNKNOWN:
      break;
    case ID_ITEM:
      return (void *)ItemGetByIID(PORT_GADDR(void *, PORT_GET_BE32(&PORT_BPTR(u32, SKILL->ALL)[i])));
    }
  }
  return NULL;
}
