#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/unit_has_beast_accessory.h"
#include "game/proto/unit_tst_skill.h"
#include "game/unit/unit_record.h"

static inline void remove_skills(u32 *UNIT_SKILLS, u32 *CLASS_SKILLS) {
  UNIT_SKILLS[0] &= ~CLASS_SKILLS[0]; UNIT_SKILLS[1] &= ~CLASS_SKILLS[1]; UNIT_SKILLS[2] &= ~CLASS_SKILLS[2]; UNIT_SKILLS[3] &= ~CLASS_SKILLS[3];
}
static inline void add_skills(u32 *UNIT_SKILLS, u32 *CLASS_SKILLS) {
  UNIT_SKILLS[0] |= CLASS_SKILLS[0]; UNIT_SKILLS[1] |= CLASS_SKILLS[1]; UNIT_SKILLS[2] |= CLASS_SKILLS[2]; UNIT_SKILLS[3] |= CLASS_SKILLS[3];
}

// puts a laguz into beast form or back into human form, unless its form is fixed by a skill or an accessory. the class changes to
// its counterpart, brings its own skills and fills or empties the gauge
void UnitSetBeastForm(Unit802BB9C4 *UNIT, u8 TO_BEAST) {
  if (!UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE)) return;
  if (UnitTstSkill(UNIT->SKILLS, SID_FIXEDBEAST)) return;
  if ((u8)UnitHasBeastAccessory(UNIT)) return;
  if (TO_BEAST) {
    if (UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE)) return;
  } else {
    if (!UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE)) return;
  }
  remove_skills(UNIT->SKILLW, UNIT->CLASS->SKILLW);
  UNIT->CLASS = PORT_PTR(char, UNIT->CLASS->COUNTERPART) ? IdentFind(PORT_PTR(char, UNIT->CLASS->COUNTERPART)) : NULL;
  add_skills(UNIT->SKILLW, UNIT->CLASS->SKILLW);
  UNIT->FLAGS &= ~0x2000;
  if (UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE)) UNIT->GAUGE = TRANSFORM_FULL;
  else UNIT->GAUGE = 0;
  UnitNoteBeastAccessory(UNIT);
}
