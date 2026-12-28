#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"

void AiMoveToward(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
u8 AiFindMapExit(void *arg0, s32 arg1, sptr arg2, sptr arg3);

// sends a unit to the nearest tile where it can leave the map, and off it when it gets there
u8 AiLeaveMap(void *UNIT) {
  s16 EXIT_X;
  s16 EXIT_Y;

  if (AiFindMapExit(UNIT, 0, (sptr)&EXIT_X, (sptr)&EXIT_Y)) {
    AiMoveToward(UNIT, EXIT_X, EXIT_Y, MIND_WAIT, 0xFFFF, 1, 0, -1);
    if (lbl_803353C0.done && EXIT_X == lbl_802F99A8.X && EXIT_Y == lbl_802F99A8.Y) {
      AiSetDecisionAtTile(MIND_LEAVE, 0, EXIT_X, EXIT_Y, -1, 0, 0);
    }
    return lbl_803353C0.done;
  }
  return 0;
}
