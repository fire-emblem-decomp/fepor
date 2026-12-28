#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row_record.h"
#include "game/unit/unit_record.h"
#include "game/map/dispos_record.h"
#include "game/proto/ident_base.h"

// gives a unit the behaviours its placement names: for its action, its move, for healing itself, and what it looks for in a target
void UnitSetBehaviours(Unit802BB9C4 *UNIT, Dispos8010832C *PLACEMENT) {
  void *MOVE;
  void *HEAL;
  AiEnt80375BA0 *ROW;
  AiName80375BA0 *NAME;
  AiMoveType *TARGETS;

  HEAL = PLACEMENT->AI[2];
  MOVE = PLACEMENT->AI[1];

  ROW = IdentFind(PLACEMENT->AI[0]);
  if (ROW != NULL) {
    UNIT->ATTACK_BEHAVIOUR = PORT_BPTR(void, ROW->x14.ptr);
    UNIT->ATTACK_STEP = 0;
  }
  ROW = IdentFind(MOVE);
  if (ROW != NULL) {
    UNIT->MOVE_BEHAVIOUR = PORT_BPTR(void, ROW->x14.ptr);
    UNIT->MOVE_STEP = 0;
  }
  NAME = IdentFind(HEAL);
  if (NAME != NULL) {
    UNIT->HEAL_BEHAVIOUR = PORT_BPTR(char, *NAME);
  }
  TARGETS = IdentFind(PLACEMENT->AI[3]);
  if (TARGETS != NULL) {
    UNIT->AI = PORT_BPTR(char, TARGETS->NAME);
  }
}
