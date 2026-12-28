#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/battle/hp_gauge_widget.h"

// gives hp back to a gauge, one every three ticks
void GaugeHeal(void *OBJECT, s32 CHANGE) {
    Gauge8019A5DC *GAUGE = (Gauge8019A5DC *)OBJECT;
    s32 TARGET;
    s32 HP;

    TARGET = GAUGE->TARGET_HP;
    HP = GAUGE->HP;
    if (TARGET != HP) {
        GAUGE->TARGET_HP = (s32) (TARGET + CHANGE);
    } else {
        GAUGE->TARGET_HP = (s32) (HP + CHANGE);
    }
    GAUGE->TIMER = 3;
}
