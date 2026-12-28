#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_get_build.h"
#include "game/proto/battle_functions.h"
#pragma use_lmw_stmw on

#include "game/battle/battle_record.h"

// the stat changes of a promotion for its display: side 0 is the unit as it is, side 1 a copy that gets promoted, and the
// differences go into the log
void BattleSetUpClassChange(Battle8033AEAC *BATTLE, void *UNIT) {
    s8 SKILL;
    s8 SPEED;
    s8 HP;
    s8 LUCK;
    s8 DEFENSE;
    s8 STRENGTH;
    u8 *LOG;
    s8 RESISTANCE;
    s8 MOVE;
    s8 MAGIC;
    s8 BUILD;

    BattleSetUpUnits(BATTLE, (Unit802BB9C4 *)UNIT, (Unit802BB9C4 *)UNIT);
    UnitPromote((Unit802BB9C4 *)&BATTLE->sides[1]);
    BATTLE->flags |= BATTLE_CLASS_CHANGE;
    BattleSideTakeWeapon(&BATTLE->sides[0], 0, -1);
    BattleSideTakeWeapon(&BATTLE->sides[1], 0, -1);
    HP = UnitGetBaseMaxHP((Unit802BB9C4 *)&BATTLE->sides[1]) - UnitGetBaseMaxHP((Unit802BB9C4 *)&BATTLE->sides[0]);
    STRENGTH = UnitGetBaseStr((Unit802BB9C4 *)&BATTLE->sides[1]) - UnitGetBaseStr((Unit802BB9C4 *)&BATTLE->sides[0]);
    MAGIC = UnitGetBaseMpow((Unit802BB9C4 *)&BATTLE->sides[1]) - UnitGetBaseMpow((Unit802BB9C4 *)&BATTLE->sides[0]);
    SKILL = UnitGetBaseTech((Unit802BB9C4 *)&BATTLE->sides[1]) - UnitGetBaseTech((Unit802BB9C4 *)&BATTLE->sides[0]);
    SPEED = UnitGetBaseQuick((Unit802BB9C4 *)&BATTLE->sides[1]) - UnitGetBaseQuick((Unit802BB9C4 *)&BATTLE->sides[0]);
    LUCK = UnitGetBaseLuck(&BATTLE->sides[1].unit) - UnitGetBaseLuck(&BATTLE->sides[0].unit);
    DEFENSE = UnitGetBaseDef((Unit802BB9C4 *)&BATTLE->sides[1]) - UnitGetBaseDef((Unit802BB9C4 *)&BATTLE->sides[0]);
    RESISTANCE = UnitGetBaseMdef((Unit802BB9C4 *)&BATTLE->sides[1]) - UnitGetBaseMdef((Unit802BB9C4 *)&BATTLE->sides[0]);
    MOVE = UnitGetMove((Unit802BB9C4 *)&BATTLE->sides[1]) - UnitGetMove((Unit802BB9C4 *)&BATTLE->sides[0]);
    BUILD = UnitGetBuild((Unit802BB9C4 *)&BATTLE->sides[1]) - UnitGetBuild((Unit802BB9C4 *)&BATTLE->sides[0]);
    LOG = (u8 *)&BATTLE->log;
    BattleLogAdd((Battle8033AEACLog *)LOG, EV_GAIN_HP, HP);
    BattleLogAdd((Battle8033AEACLog *)LOG, EV_GAIN_STRENGTH, STRENGTH);
    BattleLogAdd((Battle8033AEACLog *)LOG, EV_GAIN_MAGIC, MAGIC);
    BattleLogAdd((Battle8033AEACLog *)LOG, EV_GAIN_SKILL, SKILL);
    BattleLogAdd((Battle8033AEACLog *)LOG, EV_GAIN_SPEED, SPEED);
    BattleLogAdd((Battle8033AEACLog *)LOG, EV_GAIN_LUCK, LUCK);
    BattleLogAdd((Battle8033AEACLog *)LOG, EV_GAIN_DEFENSE, DEFENSE);
    BattleLogAdd((Battle8033AEACLog *)LOG, EV_GAIN_RESISTANCE, RESISTANCE);
    BattleLogAdd((Battle8033AEACLog *)LOG, EV_GAIN_MOVE, MOVE);
    BattleLogAdd((Battle8033AEACLog *)LOG, EV_GAIN_BUILD, BUILD);
    BattleSetScenery(BATTLE);
}
