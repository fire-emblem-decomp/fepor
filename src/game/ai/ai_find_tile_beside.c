#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_danger.h"
#include "game/map/map_neighbors.h"
#pragma use_lmw_stmw on

#include "game/ai/ai_directions.h"

s32 AiScoreTerrain(void *unit, s32 x, s32 y);
s32 AiScoreNeighbours(void *arg0, s32 x, s32 y);

// the best of the four tiles around a target that the unit can move to: terrain and units around it less the danger
s32 AiFindTileBeside(u8 *UNIT, s16 TARGET_X, s16 TARGET_Y, s16 *OUT_X, s16 *OUT_Y) {
  Map802D49F8 *MAP;
  s16 FROM_X;
  s16 FROM_Y;
  s16 X;
  s16 Y;
  s32 BEST;
  s32 SCORE;
  s32 i;
  u8 ID;

  MAP = &lbl_802D49F8;
  FROM_X = TARGET_X;
  FROM_Y = TARGET_Y;
  BEST = 0x80000000;
  SCORE = 0;
  for (i = 0; i < 4; i++) {
    X = FROM_X + lbl_8027CE70[i].dx;
    Y = FROM_Y + lbl_8027CE70[i].dy;
    if (map_neighbor_distance(MAP, (s8)X + MAP_NEIGHBOR_ROW(Y)) >= 0 && MAP->NO_STOP[(s8)X + MAP_NEIGHBOR_ROW(Y)] == 0) {
      ID = MAP->units[(s8)X + MAP_NEIGHBOR_ROW(Y)];
      if (ID == 0 || ID == ((Unit802BB9C4 *)UNIT)->ID) {
        SCORE += AiScoreTerrain(UNIT, X, Y);
        SCORE += AiScoreNeighbours(UNIT, X, Y);
        SCORE -= (AiDangerAt(X, Y) >> 4) & 0xFFF;
        if (BEST < SCORE) {
          *OUT_X = X;
          BEST = SCORE;
          *OUT_Y = Y;
        }
      }
    }
    SCORE = 0;
  }
  return BEST != 0x80000000;
}
