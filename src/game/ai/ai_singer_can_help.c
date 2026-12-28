#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/unit/unit_record.h"

// the rule for a chant: the friend has had its turn and is no singer
s32 AiSingerCanHelp(Unit802BB9C4 *SINGER, Unit802BB9C4 *FRIEND) {
  (void)SINGER;
  if (UnitTstSkill(FRIEND->SKILLS, SID_CHANT)) {
    return 0;
  }
  return FRIEND->FLAGS & UNIT_ACTED;
}
