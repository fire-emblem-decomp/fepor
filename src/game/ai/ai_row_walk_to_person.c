#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/ai_search.h"
#include "game/ai/ai_row_record.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"

// row 201: walks to a person. once beside it the decision is dropped, so that a later row can act
void AiRowWalkToPerson(void *SELF)
{
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)SELF;
  s16 X;
  s16 Y;
  AiEnt80375BA0 *ROW;
  ROW = lbl_80375BA0;
  if ((!(lbl_803353C0.flags & AI_IN_PLACE)) && (!(UNIT->FLAGS2 & UNIT_AI_IN_PLACE)))
  {
    if (AiFindPerson(PORT_BPTR(void, ROW->x14.ptr), &X, &Y))
    {
      AiMoveToward(SELF, X, Y, MIND_WAIT, (u16)lbl_803353C0.DANGER_LIMIT, 1, 0, -1);
      if (AiSideIsOpen(X, Y, lbl_802F99A8.X, lbl_802F99A8.Y))
      {
        AiState803353C0 *STATE = &lbl_803353C0;
        if (STATE->state[0] != AI_RESULT_CARRIED)
        {
          lbl_802F99A8.TARGET = UnitGetByPID(PORT_BPTR(void, ROW->x14.ptr));
          STATE->state[0] = AI_RESULT_BESIDE;
          lbl_803353C0.done = 0;
        }
      }
    }
  }
  next_row(UNIT);
}
