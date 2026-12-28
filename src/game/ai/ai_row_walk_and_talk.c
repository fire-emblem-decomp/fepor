#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"
#include "game/proto/ai_functions.h"
#include "game/proto/event_runner.h"
#include "game/proto/ai_search.h"
#include "game/ai/ai_row_record.h"
#include "game/map/mind_record.h"
#include "game/map/target_list.h"
#include "game/ai/ai_state.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/kouho_selector.h"
#include "game/system/game_settings.h"

#ifdef __MWERKS__
typedef void *(*EntryLookup)(void *TABLE, s32 X, s32 Y);

typedef void (*CommandCall)(s32 A, void *B, s8 C, s8 D, s32 E, s32 F, s32 G);
#endif

#pragma push
#pragma opt_lifetimes off
// row 215: walks to a person and talks to it, when the chapter script has something for the two to say. a silenced unit
// gives up
void AiRowWalkAndTalk(Unit802BB9C4 *UNIT) {
  s16 X;
  s16 Y;
  union { AiEnt80375BA0 *ROW; Unit802BB9C4 *TARGET; } CTX;

  CTX.ROW = lbl_80375BA0;
  if (!(lbl_803353C0.flags & AI_IN_PLACE) && !(UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    if (UNIT->ST.SILENCE) {
      lbl_803353C0.state[0] = AI_RESULT_NONE;
      lbl_803353C0.state[1] = AI_RESULT_NONE;
    } else if (AiFindPerson(PORT_BPTR(char, CTX.ROW->x14.name), &X, &Y) != 0) {
      CTX.TARGET = UnitGetByPID(PORT_BPTR(char, CTX.ROW->x14.name));
      lbl_802F99A8.TARGET = CTX.TARGET;
      if ((u8)EventHasTalk() == 0) {
        lbl_803353C0.state[0] = AI_RESULT_FAILED;
        lbl_803353C0.state[1] = AI_RESULT_FAILED;
      } else {
        AiMoveToward(UNIT, X, Y, MIND_WAIT, lbl_803353C0.DANGER_LIMIT, 1, 0, -1);
        AiListTalkTargets(UNIT, lbl_802F99A8.X, lbl_802F99A8.Y);
        if (KouhoListFind(&lbl_802F99C0, CTX.TARGET->X, CTX.TARGET->Y) != NULL && lbl_803353C0.state[0] != AI_RESULT_CARRIED) {
          lbl_803353C0.state[0] = AI_RESULT_TALKED;
          AiSetDecisionAtTile(MIND_TALK, (sptr)CTX.TARGET, X, Y, -1, 0, 0);
        }
      }
    }
  }
  next_row(UNIT);
}
#pragma pop
