#include "m2c/m2c_prelude.h"
#ifndef __MWERKS__
#pragma cplusplus on
#endif
#include "game/ai/steal_target_visitor.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"

// puts a target on the list with the tile the unit would stand on
void AiStealVisitUnit(StealTargetVisitor *VISITOR, Unit802BB9C4 *TARGET) {
  if ((u8)VISITOR->PREDICATE(TARGET)) {
    KouhoListAdd(&lbl_802F99C0, VISITOR->X, VISITOR->Y, TARGET->ID, 0);
  }
}
