#include "m2c/m2c_prelude.h"
#include "game/proto/ai_danger.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/ai/ai_state.h"
#include "game/unit/unit_lists.h"
#include "game/unit/unit_record.h"
#pragma use_lmw_stmw on

#include "game/proto/ai_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_stats.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
extern s32 lbl_80375118;
extern s32 lbl_8037511C;

static inline s32 *larger_of(s32 *FIRST, s32 *SECOND) {
  return *FIRST < *SECOND ? SECOND : FIRST;
}

static inline u8 outside_map(s8 X, s8 Y) {
  u8 RESULT = 0;
  if (X < lbl_802D49F8.MIN_X || lbl_802D49F8.MAX_X - 1 < X || Y < lbl_802D49F8.MIN_Y || lbl_802D49F8.MAX_Y - 1 < Y) {
    RESULT = 1;
  }
  return RESULT;
}

// gives every unit of the army its place in the order of the turns, the lowest number goes first. the placement of a unit
// names its group, inside one come hurt units that look after themselves, healers, ranged fighters, the other fighters,
// thieves, unarmed units and singers. of two alike the one with more danger on its tile and more movement goes first
s32 AiSetTurnOrder(void) {
  Map802D49F8 *MAP;
  s32 i;
  u32 BONUS;
  Unit802BB9C4 *NEXT;
  ItemRec *ITEM;
  s32 COUNT;
  Unit802BB9C4 *UNIT;
  s32 SCORE;
  s32 ORDER;

  MAP = &lbl_802D49F8;
  COUNT = 0;
  for (UNIT = lbl_802D4744[lbl_8033A708.PHASE].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    if (outside_map(UNIT->X, UNIT->Y)) {
      continue;
    }
    if ((UNIT->ST.SLEEP || UNIT->ST.PARALYSE)) {
      continue;
    }
    if (UNIT->FLAGS & (UNIT_OFF_MAP | UNIT_CARRIED | UNIT_ACTED)) {
      continue;
    }
    if (AiFollowsOrders(UNIT) && !ArmyGetOrderStep(UNIT->ORDER_ARMY)) {
      continue;
    }
    {
      s32 DANGER = (u16)AiDangerAt(UNIT->X, UNIT->Y);
      s32 MOVE = UnitGetMove(UNIT);
      SCORE = -(MOVE + DANGER);
      SCORE = SCORE + ((((s8)UNIT->TURN_GROUP) + 0x80) << 16);
    }
    if (UnitTstSkill(UNIT->SKILLS, SID_CHANT)) {
      ORDER = SCORE + 1400;
    } else if (AiSeeksHealing(UNIT) && (UNIT->FLAGS2 & UNIT_AI_HURT) && (!AiFollowsOrders(UNIT) || ArmyGetOrderStep(UNIT->ORDER_ARMY) == 6)) {
      ORDER = *larger_of(&SCORE, &lbl_80375118);
    } else if (UnitTstSkill(UNIT->SKILLS, SID_STEAL)) {
      ORDER = SCORE + 800;
    } else {
      BONUS = 1200;
      for (i = 0; i < 4; i++) {
        if (UnitGetItem(UNIT, i)->ITEM == NULL) {
          break;
        }
        ITEM = UnitGetItem(UNIT, i)->ITEM;
        if (UnitCanWieldOrCast(UNIT, ITEM)) {
          if (ITEM->flags & ITEM_STAFF) {
            if (BONUS > 200) {
              BONUS = 200;
            }
          } else if (ITEM->flags & (ITEM_WEAPON | ITEM_MAGIC)) {
            if (ItemGetMaxRangeFor(ITEM, UNIT) > 1) {
              if (BONUS > 400) {
                BONUS = 400;
              }
            } else if (BONUS > 600) {
              BONUS = 600;
            }
          }
        }
      }
      SCORE += BONUS;
      ORDER = *larger_of(&SCORE, &lbl_8037511C);
    }
    UNIT->TURN_ORDER = ORDER;
    lbl_803353C0.units[COUNT++] = UNIT;
  }
  return COUNT;
}
