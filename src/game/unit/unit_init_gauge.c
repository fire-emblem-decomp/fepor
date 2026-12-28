#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"

// the gauge a laguz starts with: full in beast form, else what its person record says
void UnitInitGauge(Unit802BB9C4 *UNIT) {
    if (UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE) != 0) {
        if (UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE) != 0) {
            UNIT->GAUGE = TRANSFORM_FULL;
            return;
        }
        UNIT->GAUGE = (u8) UNIT->PERSON->START_GAUGE;
    }
}
