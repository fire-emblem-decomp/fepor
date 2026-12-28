#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/proto/unit_functions.h"
#include "game/ai/ai_row_record.h"
#include "game/ai/ai_state.h"
#include "game/unit/unit_record.h"

#ifdef __MWERKS__
static inline void inc(Unit802BB9C4 *UNIT) {
  if (!lbl_80375B9C) {
    UNIT->ATTACK_STEP++;
  } else {
    UNIT->MOVE_STEP++;
  }
}

// row 3: takes up the action behaviour x14 and the move behaviour x18, each starts at its first row. the turn begins again
// when the running one was replaced
void AiRowSetBehaviours(Unit802BB9C4 *SELF) {
  u32 ATTACK;
  u32 MOVE;
  AiEnt80375BA0 *ROW = lbl_80375BA0;
  ATTACK = PORT_RD32(u32, ROW->x14.val);
  MOVE = PORT_RD32(u32, ROW->x18.val);
  if (ATTACK != 0) {
    UnitSetCpAttackSeq(SELF, ATTACK);
    SELF->ATTACK_STEP = 0;
  }
  if (MOVE != 0) {
    UnitSetCpMoveSeq(SELF, MOVE);
    SELF->MOVE_STEP = 0;
  }
  SELF->FLAGS2 &= ~UNIT_AI_LEAVING;
  if ((lbl_80375B9C == 0 && ATTACK == 0) || (lbl_80375B9C == 1 && MOVE == 0)) {
    inc(SELF);
  } else {
    lbl_803353C0.step = 0;
    lbl_80375B98 = 1;
  }
  if (ATTACK != 0 && MOVE != 0) {
    SELF->TIMES_DONE = 0;
    SELF->ROUTE_POINT = 0;
  }
}
#else
void AiRowSetBehaviours(u8 *SELF) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)SELF;
  const char *ATTACK = PORT_BPTR(char, lbl_80375BA0->x14.name);
  const char *MOVE = PORT_BPTR(char, lbl_80375BA0->x18.name);
  if (ATTACK != NULL) {
    UnitSetCpAttackSeq(UNIT, (sptr)ATTACK);
    UNIT->ATTACK_STEP = 0;
  }
  if (MOVE != NULL) {
    UnitSetCpMoveSeq(UNIT, (sptr)MOVE);
    UNIT->MOVE_STEP = 0;
  }
  UNIT->FLAGS2 &= ~UNIT_AI_LEAVING;
  if ((lbl_80375B9C == 0 && ATTACK == NULL) || (lbl_80375B9C == 1 && MOVE == NULL)) {
    next_row(UNIT);
  } else {
    lbl_803353C0.step = 0;
    lbl_80375B98 = 1;
  }
  if (ATTACK != NULL && MOVE != NULL) {
    UNIT->TIMES_DONE = 0;
    UNIT->ROUTE_POINT = 0;
  }
}
#endif
