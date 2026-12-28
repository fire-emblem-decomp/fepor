#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/battle/battle_record.h"
// the stat gains in the battle log: the eight stats in stat order, then build and movement
void BattleLogReadStatGains(s8 GAINS[10]) {
    s16 POSITION;
    Battle8033AEACLog *LOG;

    LOG = &lbl_8033AEAC.log;
    POSITION = LOG->pos;
    BattleLogReset(&LOG->pos);
    GAINS[STAT_HP] = 0;
    GAINS[STAT_STRENGTH] = 0;
    GAINS[STAT_MAGIC] = 0;
    GAINS[STAT_SKILL] = 0;
    GAINS[STAT_SPEED] = 0;
    GAINS[STAT_LUCK] = 0;
    GAINS[STAT_DEFENSE] = 0;
    GAINS[STAT_RESISTANCE] = 0;
    GAINS[8] = 0;
    GAINS[9] = 0;
    for (;;) {
        switch (LOG->events[LOG->pos].EVENT) {
        case 0:
            goto end;
        case EV_GAIN_HP:
            GAINS[STAT_HP] = LOG->events[LOG->pos].ARGUMENT;
            break;
        case EV_GAIN_STRENGTH:
            GAINS[STAT_STRENGTH] = LOG->events[LOG->pos].ARGUMENT;
            break;
        case EV_GAIN_MAGIC:
            GAINS[STAT_MAGIC] = LOG->events[LOG->pos].ARGUMENT;
            break;
        case EV_GAIN_SKILL:
            GAINS[STAT_SKILL] = LOG->events[LOG->pos].ARGUMENT;
            break;
        case EV_GAIN_SPEED:
            GAINS[STAT_SPEED] = LOG->events[LOG->pos].ARGUMENT;
            break;
        case EV_GAIN_LUCK:
            GAINS[STAT_LUCK] = LOG->events[LOG->pos].ARGUMENT;
            break;
        case EV_GAIN_DEFENSE:
            GAINS[STAT_DEFENSE] = LOG->events[LOG->pos].ARGUMENT;
            break;
        case EV_GAIN_RESISTANCE:
            GAINS[STAT_RESISTANCE] = LOG->events[LOG->pos].ARGUMENT;
            break;
        case EV_GAIN_MOVE:
            GAINS[9] = LOG->events[LOG->pos].ARGUMENT;
            break;
        case EV_GAIN_BUILD:
            GAINS[8] = LOG->events[LOG->pos].ARGUMENT;
            break;
        }
        LOG->pos++;
    }
end:
    LOG->pos = POSITION;
}
