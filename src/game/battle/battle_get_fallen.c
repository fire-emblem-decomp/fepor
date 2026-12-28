#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/battle/battle_record.h"

// the side that fell, NULL when both live or the target was a map object
char *BattleGetFallen(char *BATTLE_DATA) {
    Battle8033AEAC *BATTLE = (Battle8033AEAC *)BATTLE_DATA;
    s32 FLAGS;

    FLAGS = BATTLE->flagsS;
    if (FLAGS & BATTLE_MAP_OBJECT) {
        return NULL;
    }
    if (FLAGS & BATTLE_ONE_SIDE) {
        if ((s8) BATTLE->sides[0].unit.UHP != 0) {
            return NULL;
        }
        /* Duplicate return node #10. Try simplifying control flow for better match */
        return BATTLE_DATA;
    }
    if ((s8) BATTLE->sides[1].unit.UHP == 0) {
        return (char *)&BATTLE->sides[1];
    }
    if ((s8) BATTLE->sides[0].unit.UHP != 0) {
        return NULL;
    }
    return BATTLE_DATA;
}
