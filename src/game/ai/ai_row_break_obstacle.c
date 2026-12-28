#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/proto/ai_search.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_state.h"

s32 AiFindBreakAttack(Unit802BB9C4 *u, s16 tx, s16 ty, s16 *outX, s16 *outY, u8 *outSlot);
void AiSetDecision(s32 arg0, s8 arg1, s8 arg2, void *arg3, s8 arg4, s8 arg5, u8 arg6, s32 arg7, s32 arg8);

// row 212: breaks the nearest wall, door or other thing that breaks, or walks towards it
void AiRowBreakObstacle(u8 *SELF) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)SELF;
  s16 X;
  s16 Y;
  s16 FROM_X;
  s16 FROM_Y;
  u8 SLOT;

  if (!(lbl_803353C0.flags & AI_IN_PLACE) && !(UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    if ((u8)AiFindBreakable(SELF, 0, &X, &Y)) {
      if ((u8)AiFindBreakAttack((Unit802BB9C4 *)SELF, (s16)X, Y, &FROM_X, &FROM_Y, &SLOT)) {
        AiSetDecision(MIND_BREAK, FROM_X, FROM_Y, NULL, X, Y, SLOT, 0, 0);
      } else {
        AiMoveToward(SELF, X, Y, MIND_WAIT, lbl_803353C0.DANGER_LIMIT, 1, 0, -1);
      }
    } else {
      lbl_803353C0.state[0] = AI_RESULT_FAILED;
    }
  }
  next_row(UNIT);
}
