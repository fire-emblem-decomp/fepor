#include "m2c/m2c_prelude.h"
#include "game/proto/ident_base.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_tst_skill.h"

// 1 when the unit can use an item to promote: level 10 or more, a class above it, no laguz and no story promotion
s32 UnitCanPromote(Unit802BB9C4 *UNIT) {
  uptr NEXT_CLASS;
  void *NEXT_NAME;

  if (UnitTstSkill(UNIT->SKILLS, SID_HIGHER) != 0) {
    return 0;
  }
  if (UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE) != 0) {
    return 0;
  }
  if (UnitTstSkill(UNIT->SKILLS, SID_EVENTCC) != 0) {
    return 0;
  }
  NEXT_NAME = PORT_PTR(char, UNIT->CLASS->COUNTERPART);
  if (NEXT_NAME != NULL) {
    NEXT_CLASS = (sptr)IdentFind(NEXT_NAME);
  } else {
    NEXT_CLASS = 0;
  }
  if (NEXT_CLASS == 0) {
    return 0;
  }
  return UNIT->SLEVEL >= 10;
}
