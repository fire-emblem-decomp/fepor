#include "m2c/m2c_prelude.h"
#include "game/proto/unit_get_gauge.h"
#include "game/proto/unit_tst_skill.h"

// the transformation gauge of a laguz, always full when its beast form is fixed
u8 UnitGetGauge(Unit802BB9C4 *UNIT) {
    if (UnitTstSkill(UNIT->SKILLS, SID_FIXEDBEAST) != 0) {
        return TRANSFORM_FULL;
    }
    return UNIT->GAUGE;
}
