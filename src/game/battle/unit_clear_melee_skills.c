#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/battle_functions.h"
#include "game/proto/unit_functions.h"
#include "game/system/game_settings.h"

// takes the skills away that a magic sword or the storm sword doesn't trigger from afar
void UnitClearMeleeSkills(sptr RECORD) {
    UnitClrSkill((u32 *)(RECORD + PORT_OFFSET(Unit802BB9C4, SKILLW)), SID_SUNMOON);
    UnitClrSkill((u32 *)(RECORD + PORT_OFFSET(Unit802BB9C4, SKILLW)), SID_STARTRICK);
    UnitClrSkill((u32 *)(RECORD + PORT_OFFSET(Unit802BB9C4, SKILLW)), SID_MOONTRICK);
    UnitClrSkill((u32 *)(RECORD + PORT_OFFSET(Unit802BB9C4, SKILLW)), SID_BRIGHTNESS);
    UnitClrSkill((u32 *)(RECORD + PORT_OFFSET(Unit802BB9C4, SKILLW)), SID_SUNTRICK);
    UnitClrSkill((u32 *)(RECORD + PORT_OFFSET(Unit802BB9C4, SKILLW)), SID_RUMBLE);
    UnitClrSkill((u32 *)(RECORD + PORT_OFFSET(Unit802BB9C4, SKILLW)), SID_SNIPE);
    UnitClrSkill((u32 *)(RECORD + PORT_OFFSET(Unit802BB9C4, SKILLW)), SID_IMPACT);
    UnitClrSkill((u32 *)(RECORD + PORT_OFFSET(Unit802BB9C4, SKILLW)), SID_ASSASSINATE);
}
