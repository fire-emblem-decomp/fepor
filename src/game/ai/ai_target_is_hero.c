#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/ai_functions.h"
#include "game/map/mind_record.h"

// only ike
s32 AiTargetIsHero(Unit802BB9C4 *TARGET) {
  return TARGET == ArmyGetOrderHero(lbl_802F99A8.UNIT->ORDER_ARMY);
}
