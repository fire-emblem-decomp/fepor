#include "m2c/m2c_prelude.h"
#include "game/ai/ai_attack_functions.h"
#include "game/ai/ai_siege_target.h"
#include "game/unit/unit_record.h"

PORT_C_ENTRY s32 AiSiegeTry(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET) {
  AiSiegeScore(UNIT, TARGET);
  return 1;
}
