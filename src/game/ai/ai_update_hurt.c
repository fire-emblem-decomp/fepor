#include "m2c/m2c_prelude.h"
#include "game/ai/ai_wounds.h"
#include "game/proto/ident_base.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/ai_functions.h"

#include "game/unit/unit_record.h"

// finds out if a unit counts as hurt: below the share of its hp its behaviour names, until it is back above the second one.
// with orders it is hurt up to 80 percent
s32 AiUpdateHurt(Unit802BB9C4 *UNIT) {
s8 HP;
u32 PERCENT;
s32 HURT;
const Ai8010CD0C *LIMITS;

  if (AiFollowsOrders(UNIT)) {
    HP = UNIT->HP;
    if ((f32)HP / (f32)UnitGetMaxHP(UNIT) <= (0.800000012f)) {
      UNIT->FLAGS2 |= UNIT_AI_HURT;
      return 1;
    }
    UNIT->FLAGS2 &= ~UNIT_AI_HURT;
    return 0;
  }
  HURT = 0;
  {
    s8 MAX_HP = UnitGetMaxHP(UNIT);
    PERCENT = (100.0f) * (f32)UNIT->HP / (f32)MAX_HP;
  }
  LIMITS = (const Ai8010CD0C *)IdentFind(UNIT->HEAL_BEHAVIOUR);
  if (UNIT->FLAGS2 & UNIT_AI_HURT) {
    if (LIMITS->WELL_FROM <= PERCENT) {
      UNIT->FLAGS2 &= ~UNIT_AI_HURT;
    } else {
      HURT = 1;
    }
  } else if (LIMITS->HURT_BELOW > PERCENT) {
    HURT = 1;
    UNIT->FLAGS2 |= UNIT_AI_HURT;
  }
  return HURT;
}
