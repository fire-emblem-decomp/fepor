#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/ai_functions.h"
#include "game/proto/event_runner.h"
#include "game/proto/ai_search.h"
#include "game/ai/ai_row_record.h"
#include "game/map/mind_record.h"
#include "game/map/target_list.h"
#include "game/ai/ai_state.h"

void *KouhoListFind(void *arg0, u8 arg1, u8 arg2);
void AiSetDecision(s32 arg0, u8 arg1, u8 arg2, void *arg3, s8 arg4, s8 arg5, s32 arg6, s32 arg7, s32 arg8);

// row 218: talks to a person that stands beside the unit, when the chapter script has something for the two to say
void AiRowTalkBeside(Unit802BB9C4 *UNIT) {
  s16 TARGET_X;
  s16 TARGET_Y;
  AiEnt80375BA0 *ROW;
  Unit802BB9C4 *TARGET;

  ROW = lbl_80375BA0;
  if (AiFindPerson(PORT_BPTR(void, ROW->x14.ptr), &TARGET_X, &TARGET_Y)) {
    TARGET = UnitGetByPID(PORT_BPTR(char, ROW->x14.name));
    lbl_802F99A8.TARGET = TARGET;
    if (!(u8)EventHasTalk()) {
      lbl_803353C0.state[0] = AI_RESULT_FAILED;
      lbl_803353C0.state[1] = AI_RESULT_FAILED;
    } else {
      AiListTalkTargets(UNIT, -1, -1);
      if (KouhoListFind(&lbl_802F99C0, TARGET->UX, TARGET->UY) != NULL && lbl_803353C0.state[0] != AI_RESULT_CARRIED) {
        lbl_803353C0.state[0] = AI_RESULT_TALKED;
        AiSetDecision(MIND_TALK, UNIT->UX, UNIT->UY, TARGET, TARGET_X, TARGET_Y, -1, 0, 0);
      }
    }
  }
  next_row(UNIT);
}
