#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"

// a boss or the final boss, whom sudden death and status effects can't hurt
u8 UnitIsBoss(sptr RECORD) {
#ifdef __MWERKS__
    if (UnitTstSkill((void *)(RECORD + 0x1BC), SID_BOSS) != 0) {
        return 1;
    }
    return UnitTstSkill((void *)(RECORD + 0x1BC), SID_FINAL) != 0;
#else
    Unit802BB9C4 *UNIT = (Unit802BB9C4 *)RECORD;
    return UnitTstSkill(UNIT->SKILLS, SID_BOSS) != 0 || UnitTstSkill(UNIT->SKILLS, SID_FINAL) != 0;
#endif
}
