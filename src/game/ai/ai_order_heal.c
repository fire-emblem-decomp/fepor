#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_heal_item.h"
#include "game/proto/ai_update_hurt.h"
#include "game/unit/unit_record.h"
#include "game/battle/battle_record.h"
#include "game/ai/ai_state.h"
#include "game/proto/steal_target_filters.h"

// sees to the wounded: heals a friend, otherwise the unit looks after its own wounds with an item of its own, one out of a
// friend's bag, a tile that heals or somebody with a staff. no order an army can have leads here (ArmyGetOrderStep)
s32 AiOrderHeal(void *UNIT) {
    if (lbl_803353C0.flags & AI_IDLE) {
        return 1;
    }
    if ((AiUseHealingStaff((void *) UNIT, AiTargetIsEnemy) == 0) && (AiSeeksHealing((void *) UNIT) != 0) && ((u8)AiUpdateHurt((void *) UNIT) != 0)) {
        if ((u8)AiUseHealingItem((void *) UNIT) != 0) {
            return 1;
        }
        if (AiUseFriendsHealingItem((void *) UNIT) != 0) {
            return 1;
        }
        if (AiMoveToHealingTile((void *) UNIT) != 0) {
            AiActAfterMove((void *)UNIT);
        } else if (AiSeekHealerOrTile((void *) UNIT) != 0) {
            AiActAfterMove((void *)UNIT);
        } else if (AiSeekFriendWithItem((void *) UNIT) != 0) {
            AiActAfterMove((void *)UNIT);
        }
        goto block_15;
    }
block_15:
    return 1;
}
