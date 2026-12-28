#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_heal_item.h"
#include "game/proto/ai_update_hurt.h"
#include "game/unit/unit_record.h"
#include "game/battle/battle_record.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"
#define AI_UNIT_FLAGS(U) (((Unit802BB9C4 *)(U))->FLAGS2)

// a step of a unit's turn: when it is hurt it drinks from its own bag or a friend's, or moves to where it can be healed and
// acts from there. a unit that wants off the map goes on with that
s32 AiStepSeekHealing(void *UNIT) {
  if (lbl_803353C0.flags & AI_IDLE) {
    return 1;
  }
  if (AiSeeksHealing(UNIT) && (u8)AiUpdateHurt(UNIT)) {
    if ((u8)AiUseHealingItem(UNIT)) {
      return 1;
    }
    if (AiUseFriendsHealingItem(UNIT)) {
      return 1;
    }
    if (AI_UNIT_FLAGS(UNIT) & UNIT_AI_LEAVING) {
      if (AiLeaveMap(UNIT)) {
        if (lbl_802F99A8.MODE == MIND_WAIT) {
          AiActWhileLeaving(UNIT);
        }
        return 1;
      }
    } else if (AiMoveToHealingTile(UNIT)) {
      AiActAfterMove(UNIT);
    } else if (AiSeekHealerOrTile(UNIT)) {
      AiActAfterMove(UNIT);
    } else if (AiSeekFriendWithItem(UNIT)) {
      AiActAfterMove(UNIT);
    }
  } else if ((AI_UNIT_FLAGS(UNIT) & UNIT_AI_LEAVING) && AiLeaveMap(UNIT) && lbl_802F99A8.MODE == MIND_WAIT) {
    AiActWhileLeaving(UNIT);
  }
  return 1;
}
