#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/proto/damage_number.h"
#include "game/battle/battle_params.h"
#include "game/battle/hp_gauge_widget.h"
#include "game/battle/gauge_effect_list.h"
#include "game/battle/gauge_effect.h"
#ifndef __MWERKS__
#if PORT_CPP_VIEW
#include "game/widget/layout_items.h"
#endif
#endif

// takes hp off a gauge: the number falls, shakes and flashes, harder for a critical hit, and the effects of the skills appear over
// it. no change only shows the effects
void GaugeDamage(void *OBJECT, s32 CHANGE, s32 CRITICAL, void *EFFECTS) {
    Gauge8019A5DC *GAUGE = (Gauge8019A5DC *)OBJECT;
    GaugeEffectList *LIST = (GaugeEffectList *)EFFECTS;
    s32 TARGET;
    s32 HP;

    if (CHANGE == 0) {
        NumberShowEffects(GAUGE->NUMBER, LIST);
        if ((u32) LIST->COUNT != 0U) {
            GAUGE->FLASH_ALPHA = (f32) lbl_80376528->GAUGE_FLASH_COLOR;
            GAUGE->FLASH_SPEED = (f32) lbl_80376528->GAUGE_FLASH_SPEED;
            GAUGE->FLASH_TIME = (s32) lbl_80376528->GAUGE_FLASH_COUNT;
            GAUGE->FLASH_BACK = 1;
        }
    } else {
        TARGET = GAUGE->TARGET_HP;
        HP = GAUGE->HP;
        if (TARGET != HP) {
            GAUGE->TARGET_HP = (s32) (TARGET + CHANGE);
        } else {
            GAUGE->TARGET_HP = (s32) (HP + CHANGE);
        }
        GAUGE->TIMER = 1;
        GAUGE->FLASH_ALPHA = (f32) lbl_80376528->GAUGE_FLASH_COLOR;
        GAUGE->FLASH_SPEED = (f32) lbl_80376528->GAUGE_FLASH_SPEED;
        GAUGE->FLASH_TIME = (s32) lbl_80376528->GAUGE_FLASH_COUNT;
        GAUGE->FLASH_BACK = 0;
        if ((u32) LIST->COUNT != 0U) {
            GAUGE->FLASH_BACK = 1;
        }
        if ((s32) GAUGE->HP != 0) {
            NumberScaleTo(GAUGE->NUMBER, lbl_80376528->GAUGE_LARGE_NUMBER_SCALE, lbl_80376528->GAUGE_LARGE_NUMBER_SPEED);
        }
        if ((u8) CRITICAL != 0) {
            NumberShake(GAUGE->NUMBER, LIST, lbl_80376528->GAUGE_QUAKE_CRITICAL_POWER, lbl_80376528->GAUGE_QUAKE_CRITICAL_SPEED, lbl_80376528->GAUGE_QUAKE_CRITICAL_TIME);
            return;
        }
        NumberShake(GAUGE->NUMBER, LIST, lbl_80376528->GAUGE_QUAKE_POWER, lbl_80376528->GAUGE_QUAKE_SPEED, lbl_80376528->GAUGE_QUAKE_TIME);
    }
}
