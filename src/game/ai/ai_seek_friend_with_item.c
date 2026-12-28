#include "m2c/m2c_prelude.h"
#include "game/proto/ai_search.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/ai/ai_state.h"
#include "game/proto/steal_target_filters.h"
#pragma use_lmw_stmw on

#if defined(__MWERKS__) || !defined(__cplusplus)
u8 AiMustKeepOffTile(s8 arg0, s8 arg1);
#endif

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  return ID ? &lbl_802BB9C4[ID - 1] : NULL;
}

static inline u8 kind_of(ItemRec *ITEM) {
  if (ITEM != NULL) {
    return ITEM->TYPE;
  }
  return ITEM_KIND_NONE;
}

static inline u8 use_of(ItemRec *ITEM) {
  if (ITEM != NULL) {
    return ITEM->USE;
  }
  return ITEM_KIND_NONE;
}

// the bag slot with something that heals, -1 when there is none
static inline s8 healing_slot(Unit802BB9C4 *FRIEND) {
  ItemRec *ITEM;
  s8 FOUND;
  s8 i;

  FOUND = -1;
  for (i = 4; i < 8; i++) {
    ITEM = UnitGetItemChecked(FRIEND, i)->ITEM;
    if (ITEM == NULL) {
      break;
    }
    if (kind_of(ITEM) == ITEM_KIND_ITEM && use_of(ITEM) == ITEM_USE_HEAL) {
      FOUND = i;
      break;
    }
  }
  return FOUND;
}

// sends a hurt unit towards a friend that carries something to heal with, one with few enemies around and near to it
u8 AiSeekFriendWithItem(Unit802BB9C4 *UNIT) {
  s32 FEWEST_ENEMIES;
  u8 NEAREST;
  s16 BEST_X;
  s16 BEST_Y;
  s32 Y;
  s32 X;
  Map802D49F8 *MAP;
  s32 ENEMIES;
  Unit802BB9C4 *FRIEND;

  if ((lbl_803353C0.flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    return 0;
  }
  MAP = &lbl_802D49F8;
  NEAREST = 0xFF;
  FEWEST_ENEMIES = 0x7FFFFFFF;
  AiMeasureMoves(UNIT, MAP_GRID_MOVE, MAP->W * MAP->H);
  for (Y = lbl_802D49F8.MIN_Y; Y <= lbl_802D49F8.MAX_Y - 1; Y++) {
    for (X = lbl_802D49F8.MIN_X; X <= lbl_802D49F8.MAX_X - 1; X++) {
      if (lbl_802D49F8.MOVE_STEPS[(s8)X + (s8)Y * 64] >= 0 && lbl_802D49F8.NO_STOP[((s8)Y << 6) + (s8)X] == 0 &&
          !AiMustKeepOffTile(X, Y) && lbl_802D49F8.units[((s8)Y << 6) + (s8)X] != 0) {
        FRIEND = unit_by_id(lbl_802D49F8.units[((s8)Y << 6) + (s8)X]);
        if (UNIT != FRIEND && ForceGetRelation(UNIT->GROUP, FRIEND->GROUP) != RELATION_HOSTILE) {
          if (healing_slot(FRIEND) >= 0) {
            ENEMIES = AiCountUnitsNear(X, Y, AiTargetIsEnemy);
            if (ENEMIES <= FEWEST_ENEMIES && MAP->TAIL.DIST[(s8)X + (s8)Y * 64] < NEAREST) {
              FEWEST_ENEMIES = ENEMIES;
              NEAREST = MAP->TAIL.DIST[(s8)X + (s8)Y * 64];
              BEST_X = X;
              BEST_Y = Y;
            }
          }
        }
      }
    }
  }
  if (FEWEST_ENEMIES != 0x7FFFFFFF && MAP->units[(0 << 6) + (s8)BEST_X + (s8)BEST_Y * 64] != UNIT->ID) {
    AiMoveToward(UNIT, BEST_X, BEST_Y, MIND_WAIT, 0xFFFF, 0, 0, -1);
  }
  return lbl_803353C0.done;
}
