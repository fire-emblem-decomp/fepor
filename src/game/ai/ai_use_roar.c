#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/unit/unit_ids.h"
#include "game/proto/ai_functions.h"
// units that decide on their own never use roar, whether they have used it before or not
#ifdef __MWERKS__
s32
#else
u8
#endif
AiUseRoar(Unit802BB9C4 *UNIT, StealTargetPredicate FILTER) {
  return ((UNIT->FLAGS) & UNIT_ROARED) ? 0 : 0;
}
