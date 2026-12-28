#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/unit/unit_record.h"

// takes every battle skill off a unit, which nihil, discipline and shooters do. returns 0 when it had none
u8 UnitClearBattleSkills(Unit802BB9C4 *UNIT) {
    if ((UnitTstSkill(UNIT->SKILLS, SID_AMBUSH) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_FAIRNESS) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_SUNMOON) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_STARTRICK) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_SUNTRICK) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_MOONTRICK) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_CONTINUATION) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_GAMBLE) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_BLAVE) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_SNIPE) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_ANGER) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_DEFENCE) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_PRAY) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_ASSASSINATE) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_RUMBLE) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_WEAPONDESTROY) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_IMPACT) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_CHAOS) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_CONFRONT) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_BRIGHTNESS) == 0) && (UnitTstSkill(UNIT->SKILLS, SID_WINGSHIELD) == 0)) {
        return 0;
    }
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_AMBUSH);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_FAIRNESS);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_SUNMOON);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_STARTRICK);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_SUNTRICK);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_MOONTRICK);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_CONTINUATION);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_GAMBLE);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_BLAVE);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_SNIPE);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_ANGER);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_DEFENCE);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_PRAY);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_ASSASSINATE);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_RUMBLE);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_WEAPONDESTROY);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_IMPACT);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_CHAOS);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_CONFRONT);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_BRIGHTNESS);
    UnitClrSkill((u32 *)UNIT->SKILLS, SID_WINGSHIELD);
    return 1;
}
