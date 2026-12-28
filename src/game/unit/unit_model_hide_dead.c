#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_map_model.h"
#include "game/unit/unit_animation_ids.h"

// the model of a unit that has lost its last hp: one that can't die stays lying where it fell, any other is hidden
void UnitModelHideDead(char *LOSER) {
    Unit802BB9C4 *UNIT = (Unit802BB9C4 *)LOSER;
    if (UnitTstSkill(UNIT->SKILLS, SID_IMMORTAL) != 0) {
        UnitSetAnim(UNIT, UNIT_ANIM_DEAD);
        UNIT->B03 |= UNIT_MODEL_LIES;
        return;
    }
    UNIT->B03 |= UNIT_MODEL_HIDDEN;
}
