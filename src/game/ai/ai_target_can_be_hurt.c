#include "m2c/m2c_prelude.h"
#include "game/proto/unit_stats.h"
#include "game/map/mind_record.h"
#include "game/battle/battle_record.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/battle_functions.h"
#pragma use_lmw_stmw on

#ifdef __MWERKS__
// Tgt801A9EB0 with a signed slot
typedef struct {
    Unit802BB9C4 *UNIT;
    u8 X;
    u8 Y;
    s8 WEAPON_SLOT;
    u8 ANY_SLOT;
    s32 ITEM;
    s32 ON_TILE;
} Side;

extern const Side lbl_80282680;
extern const Side lbl_80282690;
#else
#include "game/ai/ai_strongest_targets.h"
typedef Tgt801A9EB0 Side;
#endif

static inline s32 can_hit(Battle8033AEAC *BATTLE) { return BATTLE->sides[0].hit != 0; }
static inline s32 damage_of(Battle8033AEAC *BATTLE) { return BATTLE->sides[0].attack - BATTLE->sides[1].defense; }

#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
#pragma opt_propagation off
// an enemy that the unit's strongest weapon can hurt, and with a hit rate above 0
s32 AiTargetCanBeHurt(Unit802BB9C4 *TARGET) {
    Side ATTACKER;
    Side DEFENDER;
    void **SLOT;
    s32 i;
    u32 POWER;
    s8 STRONGEST;
    Unit802BB9C4 *UNIT;

    UNIT = lbl_802F99A8.UNIT;
    if (ForceGetRelation(TARGET->GROUP, UNIT->GROUP) != RELATION_HOSTILE) {
        return 0;
    }
    POWER = 0;
    STRONGEST = -1;
    ATTACKER = lbl_80282680;
    ATTACKER.UNIT = UNIT;
    ATTACKER.X = UNIT->UX;
    ATTACKER.Y = UNIT->UY;
    i = POWER;
    do {
        SLOT = (void **)UnitGetItem(UNIT, i);
        if (*SLOT == NULL) {
            break;
        }
        if (UnitCanWield(UNIT, *SLOT)) {
            if ((u8)POWER < (u8)ItemSlotGetMight((ItemSlot *)SLOT)) {
                POWER = ItemSlotGetMight((ItemSlot *)SLOT);
                STRONGEST = i;
            }
        }
    } while (++i < 4);
    ATTACKER.WEAPON_SLOT = STRONGEST;
    DEFENDER = lbl_80282690;
    DEFENDER.UNIT = TARGET;
    DEFENDER.X = TARGET->UX;
    DEFENDER.Y = TARGET->UY;
    DEFENDER.WEAPON_SLOT = UnitGetEquipWepI(TARGET);
    BattleSetUpSides(&lbl_8033AEAC, (const Tgt801A9EB0 *)&ATTACKER, (const Tgt801A9EB0 *)&DEFENDER);
    BattleForecast((void *)&lbl_8033AEAC, (void *)MIND_ATTACK);
    return damage_of(&lbl_8033AEAC) * can_hit(&lbl_8033AEAC) > 0;
}
#pragma pop
