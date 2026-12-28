#include "m2c/m2c_prelude.h"
#include "game/proto/ai_search.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/system_functions.h"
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
#include "game/system/database_tables.h"

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

// sends a hurt unit towards a tile that heals or a friend with a healing staff, one with few enemies around and near to it
u8 AiSeekHealerOrTile(Unit802BB9C4 *UNIT) {
  s32 FEWEST_ENEMIES;
  u8 NEAREST;
  s16 BEST_X;
  s16 BEST_Y;
  s32 Y;
  s32 X;
  Map802D49F8 *MAP;
  s32 ENEMIES;
  Unit802BB9C4 *OTHER;

  if ((lbl_803353C0.flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    return 0;
  }
  MAP = &lbl_802D49F8;
  NEAREST = 0xFF;
  FEWEST_ENEMIES = 0x7FFFFFFF;
  AiMeasureMoves(UNIT, MAP_GRID_MOVE, MAP->W * MAP->H);
  for (Y = lbl_802D49F8.MIN_Y; Y <= lbl_802D49F8.MAX_Y - 1; Y++) {
    for (X = lbl_802D49F8.MIN_X; X <= lbl_802D49F8.MAX_X - 1; X++) {
      if (lbl_802D49F8.MOVE_STEPS[(s8)X + (s8)Y * 64] < 0 || lbl_802D49F8.NO_STOP[((s8)Y << 6) + (s8)X] != 0 ||
          AiMustKeepOffTile(X, Y)) {
        continue;
      }
      if (PORT_BPTR(Tbl8037548CStats, TerrainGet(MAP->terrain[((s8)Y << 6) + (s8)X])->STATS)->g != 0) {
        // a tile that heals is taken when the one on it can get out of the way or heals as well
        if (MAP->units[((s8)Y << 6) + (s8)X] != 0) {
          OTHER = unit_by_id(MAP->units[((s8)Y << 6) + (s8)X]);
          if (ForceGetRelation(UNIT->GROUP, OTHER->GROUP) == RELATION_HOSTILE) {
            continue;
          }
          if ((OTHER->FLAGS2 & UNIT_AI_IN_PLACE) && !(OTHER->FLAGS2 & UNIT_AI_HEALS)) {
            continue;
          }
        }
      } else {
        if (MAP->units[((s8)Y << 6) + (s8)X] == 0) {
          continue;
        }
        OTHER = unit_by_id(MAP->units[((s8)Y << 6) + (s8)X]);
        if (ForceGetRelation(UNIT->GROUP, OTHER->GROUP) == RELATION_HOSTILE) {
          continue;
        }
        if (!(OTHER->FLAGS2 & UNIT_AI_HEALS)) {
          continue;
        }
      }
      ENEMIES = AiCountUnitsNear(X, Y, AiTargetIsEnemy);
      if (ENEMIES <= FEWEST_ENEMIES && MAP->TAIL.DIST[(s8)X + (s8)Y * 64] < NEAREST) {
        FEWEST_ENEMIES = ENEMIES;
        NEAREST = MAP->TAIL.DIST[(s8)X + (s8)Y * 64];
        BEST_X = X;
        BEST_Y = Y;
      }
    }
  }
  if (FEWEST_ENEMIES != 0x7FFFFFFF && MAP->units[(0 << 6) + (s8)BEST_X + (s8)BEST_Y * 64] != UNIT->ID) {
    AiMoveToward(UNIT, BEST_X, BEST_Y, MIND_WAIT, 0xFFFF, 0, 0, -1);
  }
  return lbl_803353C0.done;
}
