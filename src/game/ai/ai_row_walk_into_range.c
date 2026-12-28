#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/proto/map_route.h"
#include "game/proto/ai_search.h"
#include "game/item/item_record.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_row_record.h"
#include "game/map/map_grids.h"
#include "game/ai/ai_state.h"
#include "game/proto/unit_stats.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/proto/ai_functions.h"
#pragma use_lmw_stmw on

static inline u8 min_range(ItemRec *ITEM) {
  return ITEM ? ITEM->COMBAT[ITEM_MIN_RANGE] : 0;
}

static inline u8 any_tile(const AiEnt80375BA0 *ROW) {
  return PORT_RD32(s32, ROW->xC) != 0;
}

static inline u16 danger_limit(const AiState803353C0 *STATE) {
  return STATE->DANGER_LIMIT;
}

// row 217: walks to the nearest target like row 206, but a unit with a ranged weapon goes no nearer than its weapon needs
void AiRowWalkIntoRange(Unit802BB9C4 *UNIT) {
  s16 SHOT_X;
  s16 SHOT_Y;
  s16 Y;
  AiEnt80375BA0 *ROW;
  s16 X;
  s16 NEAREST;
  s32 i;
  ItemSlot *SLOT;

  if (!(UNIT->FLAGS2 & UNIT_AI_RANGED)) {
    ROW = lbl_80375BA0;
    if (!(lbl_803353C0.flags & AI_IN_PLACE) && !(UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
      if ((u8)AiFindNearestUnit(row_targets(ROW), UNIT, &X, &Y) == 1) {
        AiMoveToward(UNIT, X, Y, MIND_WAIT, danger_limit(&lbl_803353C0), 1, any_tile(ROW), -1);
      }
    }
    next_row(UNIT);
  } else {
    ROW = lbl_80375BA0;
    if (!(lbl_803353C0.flags & AI_IN_PLACE) && !(UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
      if ((u8)AiFindNearestUnit(row_targets(ROW), UNIT, &SHOT_X, &SHOT_Y) == 1) {
        NEAREST = 0x7FFF;
        for (i = 0; i < 4; i++) {
          SLOT = UnitGetItem(UNIT, i);
          if (SLOT->ITEM == NULL) {
            break;
          }
          if ((u8)UnitCanWield(UNIT, SLOT->ITEM)) {
            if (min_range(SLOT->ITEM) < NEAREST) {
              NEAREST = min_range(SLOT->ITEM);
            }
          }
        }
        // the tiles nearer than its weapon reaches are taken out of the move
        AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
        MapAddToDistancesAround(&lbl_802D49F8, SHOT_X, SHOT_Y, NEAREST - 1, -(UnitGetMove(UNIT) + 1));
        AiChooseTileToward(UNIT, (s16)SHOT_X, SHOT_Y, MIND_WAIT, danger_limit(&lbl_803353C0), 1, any_tile(ROW), -1);
      }
    }
    next_row(UNIT);
  }
}
