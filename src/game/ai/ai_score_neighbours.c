#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#pragma use_lmw_stmw on
#include "game/ai/ai_tile_offsets.h"

static inline Unit802BB9C4 *unit_by_id(u8 id) {
  if (id) return &lbl_802BB9C4[id - 1];
  return NULL;
}

static inline u8 outside(s16 x, s16 y) {
  u8 r = 0;
  if (x < lbl_802D49F8.MIN_X || lbl_802D49F8.MAX_X - 1 < x || y < lbl_802D49F8.MIN_Y || lbl_802D49F8.MAX_Y - 1 < y) r = 1;
  return r;
}

static inline u8 is_hostile(Unit802BB9C4 *a, Unit802BB9C4 *b) {
  return ForceGetRelation(a->GROUP, b->GROUP) == 1;
}

// the units around a tile: allies count for it and enemies against it, each with the weight of its place
s32 AiScoreNeighbours(Unit802BB9C4 *UNIT, s32 X, s32 Y) {
  s32 SCORE;
  Off8027C158 *PLACE;
  s16 NEAR_X, NEAR_Y;
  u8 id;

  PLACE = lbl_8027C158;
  SCORE = 0;
  for (; PLACE->dx != 0x7F; PLACE++) {
    NEAR_X = X + PLACE->dx;
    NEAR_Y = Y + PLACE->dy;
    if (outside(NEAR_X, NEAR_Y)) continue;
    id = lbl_802D49F8.units[(s8)NEAR_X + ((s8)NEAR_Y << 6)];
    if (id == 0) continue;
    if (is_hostile(UNIT, unit_by_id(id)) == 1) {
      SCORE -= PLACE->w;
    } else {
      SCORE += PLACE->w;
    }
  }
  return SCORE;
}
