#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"
extern const f32 lbl_80377198;

// adds the growth of a fight to the unit's counters, each rounded and held within a byte
void UnitAddGrowth(void *RECORD, void *GROWTH) {
    Unit802BB9C4 *UNIT = (Unit802BB9C4 *)RECORD;
    const f32 *GAIN = (const f32 *)GROWTH;
    s16 RESISTANCE;
    s16 HP;
    s16 STRENGTH;
    s16 MAGIC;
    s16 SKILL;
    s16 SPEED;
    s16 LUCK;
    s16 DEFENSE;

    HP = UNIT->GROW[STAT_HP] + (s32) (lbl_80377198 + GAIN[STAT_HP]);
    if (HP < 0) {
        HP = 0;
    }
    if (HP > 0xFF) {
        HP = 0xFF;
    }
    UNIT->GROW[STAT_HP] = (u8) HP;
    STRENGTH = UNIT->GROW[STAT_STRENGTH] + (s32) (lbl_80377198 + GAIN[STAT_STRENGTH]);
    if (STRENGTH < 0) {
        STRENGTH = 0;
    }
    if (STRENGTH > 0xFF) {
        STRENGTH = 0xFF;
    }
    UNIT->GROW[STAT_STRENGTH] = (u8) STRENGTH;
    MAGIC = UNIT->GROW[STAT_MAGIC] + (s32) (lbl_80377198 + GAIN[STAT_MAGIC]);
    if (MAGIC < 0) {
        MAGIC = 0;
    }
    if (MAGIC > 0xFF) {
        MAGIC = 0xFF;
    }
    UNIT->GROW[STAT_MAGIC] = (u8) MAGIC;
    SKILL = UNIT->GROW[STAT_SKILL] + (s32) (lbl_80377198 + GAIN[STAT_SKILL]);
    if (SKILL < 0) {
        SKILL = 0;
    }
    if (SKILL > 0xFF) {
        SKILL = 0xFF;
    }
    UNIT->GROW[STAT_SKILL] = (u8) SKILL;
    SPEED = UNIT->GROW[STAT_SPEED] + (s32) (lbl_80377198 + GAIN[STAT_SPEED]);
    if (SPEED < 0) {
        SPEED = 0;
    }
    if (SPEED > 0xFF) {
        SPEED = 0xFF;
    }
    UNIT->GROW[STAT_SPEED] = (u8) SPEED;
    LUCK = UNIT->GROW[STAT_LUCK] + (s32) (lbl_80377198 + GAIN[STAT_LUCK]);
    if (LUCK < 0) {
        LUCK = 0;
    }
    if (LUCK > 0xFF) {
        LUCK = 0xFF;
    }
    UNIT->GROW[STAT_LUCK] = (u8) LUCK;
    DEFENSE = UNIT->GROW[STAT_DEFENSE] + (s32) (lbl_80377198 + GAIN[STAT_DEFENSE]);
    if (DEFENSE < 0) {
        DEFENSE = 0;
    }
    if (DEFENSE > 0xFF) {
        DEFENSE = 0xFF;
    }
    UNIT->GROW[STAT_DEFENSE] = (u8) DEFENSE;
    RESISTANCE = UNIT->GROW[STAT_RESISTANCE] + (s32) (lbl_80377198 + GAIN[STAT_RESISTANCE]);
    if (RESISTANCE < 0) {
        RESISTANCE = 0;
    }
    if (RESISTANCE > 0xFF) {
        RESISTANCE = 0xFF;
    }
    UNIT->GROW[STAT_RESISTANCE] = (u8) RESISTANCE;
}
