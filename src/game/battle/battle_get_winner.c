#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/battle/battle_record.h"

// the side that won, NULL when nobody fell or the target was a map object
char *BattleGetWinner(char *BATTLE_DATA) {
    Battle8033AEAC *BATTLE = (Battle8033AEAC *)BATTLE_DATA;
    s32 FLAGS;
    char *FALLEN;

    FLAGS = BATTLE->flagsS;
    if (FLAGS & BATTLE_MAP_OBJECT) {
        FALLEN = NULL;
    } else if (FLAGS & BATTLE_ONE_SIDE) {
        if ((s8) BATTLE->sides[0].unit.UHP == 0) {
            FALLEN = BATTLE_DATA;
        } else {
            FALLEN = NULL;
        }
    } else if ((s8) BATTLE->sides[1].unit.UHP == 0) {
        FALLEN = (char *)&BATTLE->sides[1];
    } else if ((s8) BATTLE->sides[0].unit.UHP == 0) {
        FALLEN = BATTLE_DATA;
    } else {
        FALLEN = NULL;
    }
    if (FALLEN == NULL) {
        return NULL;
    }
    if (FALLEN == BATTLE_DATA) {
        return (char *)&BATTLE->sides[1];
    }
    if (FALLEN != (char *) ((char *)&BATTLE->sides[1])) {
        return NULL;
    }
    return BATTLE_DATA;
}
